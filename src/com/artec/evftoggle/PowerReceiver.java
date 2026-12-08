package com.artec.evftoggle;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;

/**
 * The camera's own power notices. SUSPEND arrives about 10 s before the camera sleeps (power switch or auto power
 * off): C1 goes back to "Download Appli.", so after a battery change the first press opens the app again. RESUME
 * arrives on wake; the watcher also notices the wake by itself, this only makes it quicker.
 */
public class PowerReceiver extends BroadcastReceiver {
    static final String SUSPEND = "com.android.server.SyncAndroidService.SUSPEND";
    static final String RESUME = "com.android.server.SyncAndroidService.RESUME";

    @Override
    public void onReceive(Context context, Intent intent) {
        String action = intent == null ? null : intent.getAction();
        if (action == null || !Native.load()) return;
        try {
            if (SUSPEND.equals(action)) {
                Native.park();
            } else if (RESUME.equals(action)) {
                Native.resume();
            }
        } catch (Throwable ignored) {
            // nothing to show; C1 is left as it was
        }
    }
}
