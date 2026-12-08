#include <errno.h>
#include <jni.h>
#include <signal.h>
#include <stddef.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "drivers/backup.h"
#include "display.h"
#include "watch.h"

/*
 * libevftoggle.so, version 3. Plain C over OpenMemories-Platform's settings-store driver.
 *
 *  - toggle():  one display switch (the app, opened by C1 = Download Appli. or from the Application List)
 *  - arm():     start the C1 watcher, or tell a running one to take C1 again
 *  - park():    camera going off: C1 back to Download Appli., synced
 *  - resume():  camera woke up
 *
 * The watcher is a native process of its own (double fork, owned by init), as in version 1. An abstract unix socket
 * is both its "only one" lock and its command channel; the name disappears when it dies. See watch.h for the rules.
 */

#define WATCH_LOCK "evftoggle-watcher"
#define ACK_TIMEOUT_MS 3000

#ifndef CLOCK_BOOTTIME
#define CLOCK_BOOTTIME 7
#endif

/* ------------------------------------------------------------------------------------------- settings store */

/* one byte, or -1 */
static int read_byte(int id)
{
    unsigned char value;
    if (Backup_get_datasize(id) != (int) sizeof(value)) return -1;
    if (Backup_read(id, &value) != (int) sizeof(value)) return -1;
    return value;
}

/* 0 = written, -1 = not */
static int write_byte(int id, int value)
{
    unsigned char b = (unsigned char) value;
    if (Backup_get_datasize(id) != (int) sizeof(b)) return -1;
    return Backup_write(id >> 16, id, &b) == (int) sizeof(b) ? 0 : -1;
}

/* ------------------------------------------------------------------------------------------- one switch */

/* the display now active (1 = Viewfinder, 2 = Monitor), or a negative code and the setting left alone */
JNIEXPORT jint JNICALL Java_com_artec_evftoggle_Native_toggle(JNIEnv *env, jclass clazz)
{
    (void) env;
    (void) clazz;
    int current = read_byte(DISPLAY_ID);
    if (current < 0) return -1;
    int next = display_next(current);
    if (write_byte(DISPLAY_ID, next) < 0) return -3;
    return next;
}

/* ------------------------------------------------------------------------------------------- lock / channel */

static socklen_t lock_addr(struct sockaddr_un *a)
{
    memset(a, 0, sizeof(*a));
    a->sun_family = AF_UNIX;
    memcpy(a->sun_path + 1, WATCH_LOCK, sizeof(WATCH_LOCK) - 1);  /* sun_path[0] = 0 -> abstract name */
    return (socklen_t) (offsetof(struct sockaddr_un, sun_path) + 1 + sizeof(WATCH_LOCK) - 1);
}

/* fd of the bound lock, -2 if a watcher holds it, -1 on other errors */
static int grab_lock(void)
{
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    struct sockaddr_un a;
    socklen_t len = lock_addr(&a);
    if (bind(fd, (struct sockaddr *) &a, len) < 0) { close(fd); return -2; }
    return fd;
}

/* send one command to a running watcher and wait for its answer: 1 = done, 0 = no watcher, negative = error */
static int send_command(char cmd)
{
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    struct sockaddr_un a;
    socklen_t len = lock_addr(&a);
    if (connect(fd, (struct sockaddr *) &a, len) < 0) { close(fd); return 0; }
    struct timeval tv = { ACK_TIMEOUT_MS / 1000, (ACK_TIMEOUT_MS % 1000) * 1000 };
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
    int r = -2;
    if (write(fd, &cmd, 1) == 1) {
        char ack = 0;
        r = (read(fd, &ack, 1) == 1 && ack == WATCH_ACK) ? 1 : -3;
    }
    close(fd);
    return r;
}

/* ------------------------------------------------------------------------------------------- watcher */

static volatile sig_atomic_t terminate_requested = 0;

static void on_term(int sig)
{
    (void) sig;
    terminate_requested = 1;
}

static long long clock_ms(clockid_t id)
{
    struct timespec ts;
    if (clock_gettime(id, &ts) != 0) return -1;
    return (long long) ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

/* suspend-aware clock minus monotonic clock: it only grows while the camera sleeps */
static long long sleep_gap_ms(void)
{
    long long mono = clock_ms(CLOCK_MONOTONIC);
    long long aware = clock_ms(CLOCK_BOOTTIME);
    if (aware < 0) aware = clock_ms(CLOCK_REALTIME);   /* kernels without CLOCK_BOOTTIME */
    return aware - mono;
}

struct watcher {
    enum watch_state state;
    int last_trig;
    long long gap_ms;
};

/* make the trigger agree with the display, so the next C1 press really switches */
static void resync(struct watcher *w)
{
    int display = read_byte(DISPLAY_ID);
    int trig = read_byte(TRIG_ID);
    if (display >= 0 && trig >= 0) {
        int want = trig_for_display(display);
        if (trig != want && write_byte(TRIG_ID, want) == 0) trig = read_byte(TRIG_ID);
    }
    w->last_trig = trig;
}

/* take C1 (Download Appli. -> Deactivate Monitor) and follow it. 0 = active, -1 = C1 is not ours: stop */
static int arm(struct watcher *w)
{
    int key = read_byte(KEY_ID);
    if (key >= 0 && !key_is_ours(key)) return -1;
    int write = key_to_write_on_arm(key);
    if (write >= 0) write_byte(KEY_ID, write);
    resync(w);
    w->state = WATCH_ACTIVE;
    w->gap_ms = sleep_gap_ms();
    return 0;
}

/* camera going off: C1 back to Download Appli., written to flash, presses ignored */
static void park(struct watcher *w)
{
    int write = key_to_write_on_park(read_byte(KEY_ID));
    if (write >= 0) write_byte(KEY_ID, write);
    Backup_sync_all();
    w->state = WATCH_PARKED;
    w->gap_ms = sleep_gap_ms();
}

/* the camera woke up. 0 = go on, -1 = stop */
static int wake(struct watcher *w)
{
    if (w->state == WATCH_ACTIVE) {   /* it slept without SUSPEND reaching us: the trigger may have been reset */
        resync(w);
        w->gap_ms = sleep_gap_ms();
        return 0;
    }
    if (read_byte(KEY_ID) != KEY_DOWNLOAD_APPLI) return -1;   /* C1 got another job meanwhile */
    return arm(w);
}

/* one command from the socket. 0 = go on, -1 = exit */
static int serve(struct watcher *w, int lock)
{
    int c = accept(lock, NULL, NULL);
    if (c < 0) return 0;
    char cmd = 0, ack = WATCH_ACK;
    int r = 0;
    if (read(c, &cmd, 1) == 1) {
        switch (cmd) {
        case WATCH_CMD_ARM:    r = arm(w); break;
        case WATCH_CMD_PARK:   park(w); break;
        case WATCH_CMD_RESUME: r = wake(w); break;
        case WATCH_CMD_QUIT:   park(w); r = -1; break;
        default: break;
        }
        if (write(c, &ack, 1) != 1) { /* the sender gave up waiting; the command is done anyway */ }
    }
    close(c);
    return r;
}

static void watch_loop(int lock)
{
    struct watcher w;
    memset(&w, 0, sizeof(w));
    if (arm(&w) < 0) return;
    int polls = 0;
    while (!terminate_requested) {
        long long gap = sleep_gap_ms();
        if (slept_between(w.gap_ms, gap) && wake(&w) < 0) return;
        w.gap_ms = gap;

        if (w.state == WATCH_ACTIVE) {
            int trig = read_byte(TRIG_ID);
            if (trig >= 0) {
                if (w.last_trig >= 0 && trig != w.last_trig) write_byte(DISPLAY_ID, display_for_trig(trig));
                w.last_trig = trig;
            }
            if (++polls >= KEY_CHECK_POLLS) {
                polls = 0;
                if (active_key_says_stop(read_byte(KEY_ID))) return;   /* the user gave C1 another job */
            }
        }

        fd_set rd;
        FD_ZERO(&rd);
        FD_SET(lock, &rd);
        struct timeval tv = { 0, POLL_MS * 1000 };
        if (select(lock + 1, &rd, NULL, NULL, &tv) > 0 && serve(&w, lock) < 0) return;
    }
    /* SIGTERM: a real shutdown. Leave C1 on Download Appli. for the next start. */
    park(&w);
}

static void watcher_main(int lock)
{
    /* sigaction only: signal() links to bsd_signal, which the camera's libc may lack */
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_term;
    sigaction(SIGTERM, &sa, NULL);
    sa.sa_handler = SIG_IGN;
    sigaction(SIGHUP, &sa, NULL);
    sigaction(SIGPIPE, &sa, NULL);
    watch_loop(lock);
    close(lock);
    _exit(0);
}

/* 0 = started, 1 = someone else started one a moment ago, negative = could not start */
static int start_watcher(void)
{
    int lock = grab_lock();
    if (lock == -2) return 1;
    if (lock < 0) return -1;
    if (listen(lock, 4) < 0) { close(lock); return -3; }
    pid_t pid = fork();
    if (pid < 0) { close(lock); return -2; }
    if (pid == 0) {
        /* first child: new session, then fork again so the watcher belongs to init, not to the app */
        setsid();
        if (fork() != 0) _exit(0);
        watcher_main(lock);
    }
    close(lock);   /* the watcher keeps its own copy */
    int status;
    waitpid(pid, &status, 0);
    return 0;
}

/* ------------------------------------------------------------------------------------------- JNI */

/* app opened: 0 = watcher started, 1 = running watcher re-armed, 2 = C1 is not ours (nothing done),
 * negative = error */
JNIEXPORT jint JNICALL Java_com_artec_evftoggle_Native_arm(JNIEnv *env, jclass clazz)
{
    (void) env;
    (void) clazz;
    int key = read_byte(KEY_ID);
    if (key >= 0 && !key_is_ours(key)) return 2;
    int r = send_command(WATCH_CMD_ARM);
    if (r != 0) return r;
    r = start_watcher();
    if (r == 1) return send_command(WATCH_CMD_ARM) == 1 ? 1 : -4;
    return r;
}

/* camera going off: 1 = watcher parked; otherwise C1 is put back directly if it was ours, and the result is 0 (no
 * watcher) or the negative error of a watcher that did not answer */
JNIEXPORT jint JNICALL Java_com_artec_evftoggle_Native_park(JNIEnv *env, jclass clazz)
{
    (void) env;
    (void) clazz;
    int r = send_command(WATCH_CMD_PARK);
    if (r == 1) return 1;
    int write = key_to_write_on_park(read_byte(KEY_ID));
    if (write >= 0) {
        write_byte(KEY_ID, write);
        Backup_sync_all();
    }
    return r;
}

/* camera woke up: 1 = told the watcher, 0 = no watcher, negative = error */
JNIEXPORT jint JNICALL Java_com_artec_evftoggle_Native_resume(JNIEnv *env, jclass clazz)
{
    (void) env;
    (void) clazz;
    return send_command(WATCH_CMD_RESUME);
}
