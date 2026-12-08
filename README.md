<p align="center">
  <img src="dist/icon-512.png" width="96" alt="EVFToggle icon">
</p>

<h1 align="center">EVFToggle</h1>

<p align="center">
  Switch between the viewfinder and the rear screen with one button on the <b>Sony A6000</b>.<br>
  <sub>
    <a href="#installing">Install it</a> ·
    <a href="#how-it-works">How it works</a>
  </sub>
</p>

---

**Contents**

- [What it is](#what-it-is)
- [Why I made this](#why-i-made-this)
- [Compatibility](#compatibility)
- [Installing](#installing)
- [Setting it up](#setting-it-up)
- [Using it](#using-it)
- [What it changes](#what-it-changes)
- [Updating from 1.x](#updating-from-1x)
- [Uninstalling](#uninstalling)
- [Troubleshooting](#troubleshooting)
- [How it works](#how-it-works)
- [For developers](#for-developers)
- [Credits](#credits)
- [Special thanks](#special-thanks)

---

## What it is

EVFToggle is a tiny app that runs on the Sony A6000 itself. Set **C1** to open it, and from then on every press of
C1 moves the picture between the viewfinder and the rear screen, at once.

The A6300 lets you put *Finder/Monitor* on a custom button. The A6000 doesn't; that option isn't in its menu. What
the A6000 *can* put on a button is *Download Appli.*, which opens an app of your choice. EVFToggle is that app: the
first press after switching the camera on opens it, it switches the display and starts a tiny watcher. From then on
C1 switches without opening anything, as fast as a built-in button.

> **note.** It works straight after turning the camera on, after a normal power-off and after taking the battery out:
> just before the camera goes to sleep, C1 is set back to open the app. It only knows Viewfinder and Monitor: if
> FINDER/MONITOR was on *Auto*, the first C1 press takes you off Auto.

## Why I made this

I hate switching displays on the A6000. Doing it by hand means `MENU → Setup → FINDER/MONITOR`, scrolling to the
right option and backing out again, every single time. That's fine once a day. It's not fine when I'm moving between
shooting at eye level and holding the camera low.

Auto mode is supposed to fix that, and I hate it too. The eye sensor sits right under the viewfinder, so my hand, my
shirt or the camera strap flips it to the viewfinder when I don't want it. The rear screen goes black in the middle of
framing a shot, and I end up pulling the camera away from my body to get it back.

So now C1 does it. One press, and it goes where I tell it to.

## Compatibility

Built for and tested on one camera. Other bodies keep their settings under different IDs, so don't expect it to work
on them.

✅ tested · ❔ untested · ❌ not needed or won't work

| camera | model code | status | comment |
| --- | --- | --- | --- |
| **A6000** | ILCE-6000 | ✅ | firmware 3.21 |
| A7, A7R, A7S | ILCE-7, ILCE-7R, ILCE-7S | ❔ | same problem: no *Finder/Monitor Sel.* on custom keys. Runs camera apps, but IDs probably differ |
| A7 II | ILCE-7M2 | ❔ | reports conflict; may depend on firmware version |
| NEX-6, NEX-7 | NEX-6, NEX-7 | ❔ | probably the same problem, unconfirmed |
| A6300, A6500 | ILCE-6300, ILCE-6500 | ❌ | not needed: *Finder/Monitor Sel.* is already a custom key option |
| A7R II, A7S II and later | ILCE-7RM2, ILCE-7SM2, … | ❌ | not needed: *Finder/Monitor Sel.* is already a custom key option |
| A5000, A5100 | ILCE-5000, ILCE-5100 | ❌ | no viewfinder, nothing to switch to |

## Installing

About ten minutes, once. You need the camera, a USB cable, a charged battery and a Windows, Mac or Linux computer.

**1. Get the installer tool.** It's called *Sony-PMCA-RE*, by ma1co. Download `pmca-gui` (or `pmca-console`) from
its [releases page](https://github.com/ma1co/Sony-PMCA-RE/releases). There's nothing to install; just run it.

**2. Download the app:** [`EVFToggle.apk`](https://github.com/Ar1anb/evf-toggle/releases/latest/download/EVFToggle.apk). That link always gives you the
newest version. Older ones are on the [releases page](https://github.com/Ar1anb/evf-toggle/releases).

**3. Prepare the camera.** In the menu, `Setup → USB Connection`, pick **MTP** or **Mass Storage**. Both work with
the installer; I use MTP. Turn the camera on and plug it in. The screen should say *USB Mode*.

**4. Install.**

- *GUI:* open `pmca-gui` → **Install** tab → pick `EVFToggle.apk` → **Install**.
- *Terminal:*

  ```
  pmca-console install -f EVFToggle.apk
  ```

The camera flickers and switches modes by itself for about a minute. Leave it alone and watch the computer, which
prints `Task completed successfully` when it's done.

**5. Unplug** and [set up C1](#setting-it-up).

Updating? Turn it off and remove the old version first (see [Uninstalling](#uninstalling)). The camera won't
install a new version over an old one that was signed with a different key, and removing it first avoids that.

## Setting it up

Once, after installing:

1. `MENU → Custom Key Settings → Custom Button 1` → **Download Appli.**
2. Choose **EVF Toggle** as the app it opens.

That's all. Nothing else needs opening or switching on.

## Using it

Press **C1**:

| press | result |
| --- | --- |
| first after switching on | opens the app for a moment: the picture moves to the other display |
| next | back the other way, instantly (no app opens) |

Opening EVF Toggle from the Application List does the same as a first press: it switches once and starts the
watcher.

To turn it off, give C1 another job in `Custom Key Settings`: the watcher sees that and stops by itself.

**One gap:** if the battery is pulled while the camera is **on**, C1 is left on *Deactivate Monitor* with nothing
watching it, so C1 only turns the screen off. Open EVF Toggle once from the Application List and it is back.

**Not tested yet:** pressing C1 while recording a movie, and while the camera is still writing a burst to the card.
Try it once with something you don't mind losing before you rely on it there.

## What it changes

- **FINDER/MONITOR** (the same setting as `MENU → Setup → FINDER/MONITOR`) is set to Viewfinder or Monitor on each
  press.
- **C1** switches between *Download Appli.* (while the camera is off) and *Deactivate Monitor* (while it is on),
  but only while it is one of those two. If you give C1 any other job, EVFToggle never touches it.
- The state of *Deactivate Monitor* is set to match the display, so the next press always switches.

No firmware is touched and nothing is unlocked. A small watcher process runs while the camera is on.

## Updating from 1.x or 2.x

1. From 1.x only: turn the old watcher off (open the old EVFToggle and press centre on **RUNNING**, or take the
   battery out).
2. Remove the old version, install this one (see [Installing](#installing)).
3. Set C1 as in [Setting it up](#setting-it-up).

## Uninstalling

`MENU → Application → Application Management → Manage and Remove → EVFToggle`.

Then give C1 another job in `Custom Key Settings`, and if you like, set `MENU → Setup → FINDER/MONITOR → Auto` to get
the eye sensor back.

## Troubleshooting

| what you see | what to do |
| --- | --- |
| `No devices found` when installing | Camera on and showing *USB Mode*. Try the other USB Connection setting (MTP or Mass Storage), another cable or another port |
| Install refused | Old version still on the camera. Remove it first |
| C1 opens another app | C1's *Download Appli.* points at a different app. Set it again, see [Setting it up](#setting-it-up) |
| C1 turns the screen black but the viewfinder stays off | The watcher is not running (battery pulled while on). Open EVF Toggle once from the Application List |
| C1 does nothing | Check C1 is still *Download Appli.* with EVF Toggle. If it is, please open an issue |

## How it works

The app uses three settings from the camera's settings store:

| ID | what it is | values |
| --- | --- | --- |
| `0x010708e0` | active display | `01` = Viewfinder, `02` = Monitor. Takes effect at once |
| `0x01070c71` | C1's function | `5b` = *Download Appli.*, `34` = *Deactivate Monitor* |
| `0x01070b09` | *Deactivate Monitor* state | `01` = monitor deactivated, `00` = active |

**First press.** While the camera is off, C1 is *Download Appli.*, so the first press opens `ToggleActivity` (no
window, no history). It switches the display once and starts the watcher, then finishes.

**The watcher** is a native process (double fork, owned by init, as in version 1). It sets C1 to *Deactivate
Monitor* and sets that function's state to match the display. Ten times a second it reads the state: each C1 press
flips it, and the watcher writes the matching display (deactivated monitor = viewfinder, so the rear screen is never
left black). Once a second it checks C1: if C1 now has another job, it stops. An abstract unix socket is both its
"only one" lock and its command channel.

**Power-off.** About 10 s before the camera sleeps (power switch or auto power-off), Android sends
`com.android.server.SyncAndroidService.SUSPEND`. Unlike `BOOT_COMPLETED`, it reaches installed apps, even closed ones
(seen in the a6000 emulator). `PowerReceiver` asks the watcher to park: C1 goes back to *Download Appli.* and the
settings are synced to flash. With no watcher, the receiver does it itself. A watcher stopped by `SIGTERM` (a real
shutdown) does the same.

**Wake.** The watcher survives the sleep. It notices the wake from the jump of `CLOCK_BOOTTIME` against
`CLOCK_MONOTONIC`, or from `SyncAndroidService.RESUME`, sets C1 to *Deactivate Monitor* again and resyncs.

So after a battery change, or if the watcher died while the camera was off, C1 is *Download Appli.* and the next
press starts everything again. Only a battery pull while the camera is on leaves C1 on *Deactivate Monitor* with no
watcher; opening the app once fixes it.

This began as a shell script (`evf1.sh`) run over telnet with `bk.elf`. The IDs were found by dumping
`/setting/Backup.bin` before and after changing things in the menu, and by scanning `0x01070000` to `0x01070dff`
live on the camera before and after a button press.

Something odd turned up along the way: the A6000 firmware still has the complete ND filter menu, although the camera
has no ND filter. Set C1 to `0x40` and it opens.

## For developers

| path | what's there |
| --- | --- |
| `src/com/artec/evftoggle/ToggleActivity.java` | first press: switch once, start the watcher |
| `src/com/artec/evftoggle/PowerReceiver.java` | power notices: park C1 before sleep, wake |
| `src/com/artec/evftoggle/Native.java` | the JNI calls |
| `jni/jni.c` | the switch, the watcher and its commands, over the settings-store driver |
| `jni/display.h`, `jni/watch.h` | setting IDs and rules, unit tested |
| `test/display_test.c`, `test/watch_test.c`, `tools/test.sh` | unit tests, host C compiler only |
| `.github/workflows/build.yml` | builds the apk on every push |

**Building on GitHub:** push, wait for the green tick, download from *Artifacts*. To publish, create a release and
attach the apk named exactly `EVFToggle.apk`, so the download link above keeps working.

**Building locally:** JDK 17, Android SDK (build-tools 30.0.3, platform 28), NDK **r16b** and git. Newer NDKs can't
target this camera.

```
ANDROID_NDK=/path/to/android-ndk-r16b ./build.sh     # Linux, WSL, macOS
build.cmd                                            # Windows
```

The first build clones [OpenMemories-Platform](https://github.com/ma1co/OpenMemories-Platform) into `jni/platform`;
only its settings-store driver and the `libosal_uipc` link stub are used.
The apk is signed v1 only, because the camera rejects v2 and v3 signatures.

## Credits

**Author:** [Ar1anb](https://github.com/Ar1anb). Found the setting IDs, wrote the original script, tested it on the
camera.

**[Recipe Lab](https://github.com/voxivoid/recipe-lab-sony-pmca)** by André Domingues. The project layout, build
scripts and settings-store code started as a copy of it, and this README follows its layout. MIT, see
`NOTICE-RecipeLab-LICENSE.txt`.

**[ma1co](https://github.com/ma1co)**, whose work is the reason apps can run on these cameras at all:

- [Sony-PMCA-RE](https://github.com/ma1co/Sony-PMCA-RE): the installer, and the updater shell used to dump the
  settings.
- [OpenMemories-Platform](https://github.com/ma1co/OpenMemories-Platform): the backup driver this app links against.
- [OpenMemories-Tweak](https://github.com/ma1co/OpenMemories-Tweak): telnet access, which is how the IDs were found.

Recipe Lab: MIT, © 2026 André Domingues. OpenMemories-Platform: MIT, © 2017 ma1co.

## Special thanks

Thanks to [André Domingues](https://github.com/voxivoid) (voxivoid). This app is built on top of his
[Recipe Lab](https://github.com/voxivoid/recipe-lab-sony-pmca): the build scripts, the settings code and the README
layout all came from there.
