#pragma once

/*
 * The one setting EVFToggle changes, and the rule it applies. Plain C with no camera headers, so the rule is unit
 * tested on the host (test/display_test.c, run by tools/test.sh).
 */

/* active display, 1 byte: Viewfinder or Monitor. Writing it switches straight away. */
#define DISPLAY_ID 0x010708e0
#define DISPLAY_VIEWFINDER 0x01
#define DISPLAY_MONITOR 0x02

/* Viewfinder becomes Monitor; Monitor, Auto or anything unexpected becomes Viewfinder */
static inline int display_next(int current)
{
    return (current & 0xff) == DISPLAY_VIEWFINDER ? DISPLAY_MONITOR : DISPLAY_VIEWFINDER;
}
