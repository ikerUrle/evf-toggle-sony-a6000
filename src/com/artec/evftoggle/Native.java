package com.artec.evftoggle;

/** libevftoggle.so (jni/jni.c). Every call is safe to repeat; none throws for camera errors (negative results). */
final class Native {
    private static boolean loaded;

    private Native() {}

    /** load the library once per process; false if it cannot be loaded */
    static synchronized boolean load() {
        if (!loaded) {
            try {
                System.loadLibrary("evftoggle");
                loaded = true;
            } catch (Throwable t) {
                return false;
            }
        }
        return true;
    }

    /** switch the display once; the display now active (1 or 2), or negative if nothing was changed */
    static native int toggle();

    /** start the C1 watcher or re-arm a running one: 0 started, 1 re-armed, 2 C1 has another job, negative error */
    static native int arm();

    /** camera going off: C1 back to Download Appli. 1 parked, 0 no watcher, negative error */
    static native int park();

    /** camera woke up: 1 told the watcher, 0 no watcher, negative error */
    static native int resume();
}
