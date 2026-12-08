/* Host checks of the C1 watcher rules in jni/watch.h. Run with tools/test.sh. */
#include <stdio.h>

#include "../jni/watch.h"

static int failures = 0;

static void eq(const char *what, long long want, long long got)
{
    if (want != got) {
        failures++;
        printf("FAIL %s: want %#llx, got %#llx\n", what, want, got);
    }
}

int main(void)
{
    /* IDs and codes found on the camera (README "How it works") */
    eq("C1 ID", 0x01070c71, KEY_ID);
    eq("Download Appli.", 0x5b, KEY_DOWNLOAD_APPLI);
    eq("Deactivate Monitor", 0x34, KEY_DEACTIVATE_MONITOR);
    eq("trigger ID", 0x01070b09, TRIG_ID);
    eq("trigger subsystem same as display", DISPLAY_ID >> 16, TRIG_ID >> 16);

    /* C1 is only ever touched while it is one of our two functions */
    eq("ours: download", 1, key_is_ours(0x5b));
    eq("ours: deactivate", 1, key_is_ours(0x34));
    eq("not ours: default 0x04", 0, key_is_ours(0x04));
    eq("not ours: ND menu 0x40", 0, key_is_ours(0x40));
    eq("arm: download -> deactivate", KEY_DEACTIVATE_MONITOR, key_to_write_on_arm(0x5b));
    eq("arm: deactivate stays", -1, key_to_write_on_arm(0x34));
    eq("arm: other key untouched", -1, key_to_write_on_arm(0x04));
    eq("park: deactivate -> download", KEY_DOWNLOAD_APPLI, key_to_write_on_park(0x34));
    eq("park: download stays", -1, key_to_write_on_park(0x5b));
    eq("park: other key untouched", -1, key_to_write_on_park(0x04));
    eq("park: unreadable untouched", -1, key_to_write_on_park(-1));

    /* the watcher stops when the user gives C1 another job, not on a read error */
    eq("active: deactivate keeps going", 0, active_key_says_stop(0x34));
    eq("active: other key stops", 1, active_key_says_stop(0x04));
    eq("active: download stops", 1, active_key_says_stop(0x5b));
    eq("active: read error keeps going", 0, active_key_says_stop(-1));

    /* trigger <-> display: a deactivated monitor is always the viewfinder, never a black rear screen */
    eq("deactivated -> viewfinder", DISPLAY_VIEWFINDER, display_for_trig(TRIG_DEACTIVATED));
    eq("active -> monitor", DISPLAY_MONITOR, display_for_trig(TRIG_ACTIVE));
    eq("viewfinder -> deactivated", TRIG_DEACTIVATED, trig_for_display(DISPLAY_VIEWFINDER));
    eq("monitor -> active", TRIG_ACTIVE, trig_for_display(DISPLAY_MONITOR));
    eq("auto (0) -> active", TRIG_ACTIVE, trig_for_display(0));
    eq("round trip viewfinder", DISPLAY_VIEWFINDER, display_for_trig(trig_for_display(DISPLAY_VIEWFINDER)));
    eq("round trip monitor", DISPLAY_MONITOR, display_for_trig(trig_for_display(DISPLAY_MONITOR)));
    /* after a resync the next press (trigger flips) switches the display */
    eq("press after resync on viewfinder", DISPLAY_MONITOR,
       display_for_trig(trig_for_display(DISPLAY_VIEWFINDER) ^ 1));
    eq("press after resync on monitor", DISPLAY_VIEWFINDER,
       display_for_trig(trig_for_display(DISPLAY_MONITOR) ^ 1));

    /* sleep detection */
    eq("no jump", 0, slept_between(5000, 5000));
    eq("small drift", 0, slept_between(5000, 5400));
    eq("slept 30 s", 1, slept_between(5000, 35000));
    eq("clock set back", 0, slept_between(5000, -100000));

    if (failures) {
        printf("%d test(s) failed\n", failures);
        return 1;
    }
    printf("all watcher tests passed\n");
    return 0;
}
