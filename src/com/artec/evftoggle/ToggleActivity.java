package com.artec.evftoggle;

import android.app.Activity;
import android.os.Bundle;

/**
 * Opened by C1 while C1 is "Download Appli." (the first press after the camera was off), or from the Application
 * List. It switches the display once, then starts the C1 watcher, which sets C1 to "Deactivate Monitor" and from
 * then on switches the display itself on every press, without opening the app. No window, closes at once.
 */
public class ToggleActivity extends Activity {
    @Override
    protected void onCreate(Bundle saved) {
        super.onCreate(saved);
        if (Native.load()) {
            try {
                Native.toggle();
                Native.arm();
            } catch (Throwable ignored) {
                // no window to report on: the next press tries again
            }
        }
        finish();
        overridePendingTransition(0, 0);
    }
}
