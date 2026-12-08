/* Host checks of the toggle rule in jni/display.h. Run with tools/test.sh. */
#include <stdio.h>

#include "../jni/display.h"

static int failures = 0;

static void eq(const char *what, int want, int got)
{
    if (want != got) {
        failures++;
        printf("FAIL %s: want %#x, got %#x\n", what, want, got);
    }
}

int main(void)
{
    eq("viewfinder -> monitor", DISPLAY_MONITOR, display_next(DISPLAY_VIEWFINDER));
    eq("monitor -> viewfinder", DISPLAY_VIEWFINDER, display_next(DISPLAY_MONITOR));
    eq("0 (auto?) -> viewfinder", DISPLAY_VIEWFINDER, display_next(0x00));
    eq("unknown 3 -> viewfinder", DISPLAY_VIEWFINDER, display_next(0x03));
    eq("unknown 0xff -> viewfinder", DISPLAY_VIEWFINDER, display_next(0xff));
    eq("only the low byte counts", DISPLAY_MONITOR, display_next(0x101));
    eq("twice is back", DISPLAY_VIEWFINDER, display_next(display_next(DISPLAY_VIEWFINDER)));
    eq("display ID", 0x010708e0, DISPLAY_ID);
    eq("subsystem", 0x0107, DISPLAY_ID >> 16);
    if (failures) {
        printf("%d test(s) failed\n", failures);
        return 1;
    }
    printf("all tests passed\n");
    return 0;
}
