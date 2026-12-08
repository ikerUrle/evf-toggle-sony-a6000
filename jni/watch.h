#pragma once

/*
 * Settings and rules of the C1 watcher (version 3). Plain C with no camera headers, so the rules are unit tested on
 * the host (test/watch_test.c, run by tools/test.sh).
 *
 * How C1 is used:
 *  - while the camera is off, C1 is "Download Appli." (EVF Toggle). The first press after power-on opens the app,
 *    which switches the display and starts (or re-arms) the watcher;
 *  - while the watcher runs, C1 is "Deactivate Monitor". Each press flips that function's state, and the watcher
 *    follows it and switches the display at once, with no app start;
 *  - when the camera is turned off, Android sends SyncAndroidService.SUSPEND about 10 s before it sleeps. The app's
 *    receiver asks the watcher to "park": C1 goes back to Download Appli. and is synced to flash. On wake the watcher
 *    sees the clock jump (or gets RESUME) and sets C1 to Deactivate Monitor again.
 */

#include "display.h"

/* C1 (custom button 1) function, 1 byte */
#define KEY_ID 0x01070c71
#define KEY_DOWNLOAD_APPLI 0x5b
#define KEY_DEACTIVATE_MONITOR 0x34

/* state of the "Deactivate Monitor" function, 1 byte: 1 = monitor deactivated */
#define TRIG_ID 0x01070b09
#define TRIG_DEACTIVATED 0x01
#define TRIG_ACTIVE 0x00

/* how often the watcher reads the trigger, and how many polls between checks of C1 itself */
#define POLL_MS 100
#define KEY_CHECK_POLLS 10

/* a jump of the suspend-aware clock against the monotonic clock larger than this means the camera slept */
#define RESUME_JUMP_MS 2000

/* EVF Toggle may change C1 only when it is one of its two functions: never take over a key the user gave
 * another job */
static inline int key_is_ours(int key)
{
    key &= 0xff;
    return key == KEY_DOWNLOAD_APPLI || key == KEY_DEACTIVATE_MONITOR;
}

/* the display that matches a trigger state: a deactivated monitor means the viewfinder, so the rear screen is
 * never left black */
static inline int display_for_trig(int trig)
{
    return (trig & 0xff) == TRIG_DEACTIVATED ? DISPLAY_VIEWFINDER : DISPLAY_MONITOR;
}

/* the trigger state that matches a display, so that the next C1 press switches it */
static inline int trig_for_display(int display)
{
    return (display & 0xff) == DISPLAY_VIEWFINDER ? TRIG_DEACTIVATED : TRIG_ACTIVE;
}

/* gaps are (suspend-aware clock - monotonic clock) in ms; the monotonic clock stops while the camera sleeps */
static inline int slept_between(long long gap_before_ms, long long gap_now_ms)
{
    return gap_now_ms - gap_before_ms > RESUME_JUMP_MS;
}

/* watcher states */
enum watch_state {
    WATCH_ACTIVE,   /* C1 = Deactivate Monitor, presses switch the display */
    WATCH_PARKED,   /* camera going off: C1 = Download Appli., presses ignored until wake or the app re-arms */
};

/* commands over the watcher's socket, one byte each; the watcher answers WATCH_ACK when done */
#define WATCH_CMD_ARM 'a'      /* app opened: C1 to Deactivate Monitor, resync, active */
#define WATCH_CMD_PARK 'p'     /* camera going off: C1 to Download Appli., sync, parked */
#define WATCH_CMD_RESUME 'r'   /* camera woke up: like a detected clock jump */
#define WATCH_CMD_QUIT 'q'     /* park and exit */
#define WATCH_ACK 'k'

/* what to do with C1 when arming: the value to write, or -1 to leave it (already right, or not ours) */
static inline int key_to_write_on_arm(int key)
{
    return (key & 0xff) == KEY_DOWNLOAD_APPLI ? KEY_DEACTIVATE_MONITOR : -1;
}

/* what to do with C1 when parking */
static inline int key_to_write_on_park(int key)
{
    return (key & 0xff) == KEY_DEACTIVATE_MONITOR ? KEY_DOWNLOAD_APPLI : -1;
}

/* while active, C1 must stay Deactivate Monitor: anything else means the user gave it another job, so stop.
 * An unreadable value (negative) is not a reason to stop. */
static inline int active_key_says_stop(int key)
{
    return key >= 0 && (key & 0xff) != KEY_DEACTIVATE_MONITOR;
}
