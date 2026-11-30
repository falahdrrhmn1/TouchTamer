<p align="center">
  <img src="../assets/icon.png" width="96" alt="TouchTamer icon">
</p>

<h1 align="center">TouchTamer for Linux</h1>

<p align="center">
  The same touchpad gestures and window hotkeys as the Windows version, for Linux desktops on X11.
</p>

<p align="center">
  <b>English</b> · <a href="README.id.md">Bahasa Indonesia</a>
</p>

---

TouchTamer for Linux is a small C program that runs in the background. It reads the touchpad directly, so the gestures work the same in every application.

| What you want | What you do |
|---|---|
| Change **brightness** | Hold `Ctrl`+`Shift`, then swipe up or down with **2 fingers** on the **left half** of the touchpad |
| Change **volume** | Hold `Ctrl`+`Shift`, then swipe up or down with **2 fingers** on the **right half** of the touchpad |
| **Move a window** | Put the cursor over the window, then swipe with **5 fingers** |
| Change **window size** | `Alt`+`Up` and `Alt`+`Down` |
| Change **window width** | `Alt`+`Right` and `Alt`+`Left` |
| Type **numbers** on the touchpad | Hold `Ctrl`+`Shift`, then **tap** with **1 finger** (see [Number keys](#number-keys)) |
| **Lock** number mode | Hold `Ctrl`+`Shift`, then **tap** with **2 fingers**. Leave with `Esc` or `Enter` |

It uses about 7 MB of memory and close to 0% CPU. It sleeps until the touchpad or a hotkey is used: there are no timers and no helper processes.

## Will it work on my computer?

> **Please note:** tested only on a Lenovo IdeaPad Flex 5 14ITL05 with Debian 13, XFCE and Compiz 0.8. Other setups should work if they meet the requirements below. If you try it, please [open an issue](https://github.com/falahdrrhmn1/TouchTamer/issues) and say how it went.

| You need | For |
|---|---|
| An **X11** session (Xorg) | Everything. Wayland is not supported |
| A touchpad driven by **libinput** whose name contains `Touchpad` | Gestures |
| Read access to `/dev/input/event*` (given to the logged-in user by most desktops, or join the `input` group) | Gestures |
| **systemd-logind** and a built-in backlight | Brightness |
| **PulseAudio** or **PipeWire** with `pipewire-pulse` | Volume |
| A window manager that follows EWMH (XFCE, Compiz, Openbox, ...) | Moving and resizing windows |

The `Alt`+arrow hotkeys work without a touchpad.

## Install

1. Install the build tools. On Debian or Ubuntu:

   ```sh
   sudo apt install build-essential pkg-config libgtk-3-dev libx11-dev libxi-dev libxtst-dev libxext-dev libcairo2-dev libpulse-dev
   ```

2. Build and install:

   ```sh
   cd linux
   make
   sudo make install          # puts touchtamer in /usr/local/bin
   make autostart             # settings file + start at login (for your user)
   ```

3. Start it now without logging out:

   ```sh
   touchtamer &
   ```

Only one copy runs at a time. Starting it again prints a message and exits.

## Change the settings

Edit `~/.config/touchtamer/TouchTamer.ini`, then restart TouchTamer (`pkill -x touchtamer; touchtamer &`). Every option is explained in the file.

| Setting | Default | Meaning |
|---|---|---|
| `level_gesture` | `1` | Brightness and volume gesture on or off |
| `gesture_mod` | `ctrl+shift` | Keys to hold during that gesture (`ctrl`, `alt`, `shift`, or a combination) |
| `full_height_pct` | `60` | Percent change for a swipe across the full touchpad height |
| `move_gesture` | `1` | Five-finger window move on or off |
| `move_speed_pct` | `150` | Window move speed. At 100, the full touchpad width moves one screen width |
| `size_hotkeys` | `1` | `Alt`+`Up`/`Down` on or off |
| `width_hotkeys` | `1` | `Alt`+`Left`/`Right` on or off. Turn off to keep Back/Forward in browsers |
| `suppress_scroll` | `1` | Pause touchpad scrolling during a gesture, so the page does not scroll |
| `hide_after_ms` | `850` | How long the percentage panel stays visible |
| `alpha` | `245` | Panel opacity, 40 to 255 |
| `numpad` | `1` | Number keys on the touchpad on or off |
| `debug` | `0` | `1` writes a log to `~/.cache/touchtamer/TouchTamer.log` |

Check what TouchTamer reads, without starting it: `touchtamer --check-config`.

## Number keys

While you hold `Ctrl`+`Shift`, the touchpad becomes a phone-style keypad. Tap once with one finger:

```
┌───┬───┬───┐
│ 1 │ 2 │ 3 │
├───┼───┼───┤
│ 4 │ 5 │ 6 │
├───┼───┼───┤
│ 7 │ 8 │ 9 │
├───┼───┼───┤
│ . │ 0 │ ⌫ │   ⌫ = Backspace
└───┴───┴───┘
```

- A small see-through keypad appears at the bottom centre of the screen and lights up the key you tapped. It is drawn directly with Xlib and cairo, so it shows up at once.
- The app receives the plain number, not `Ctrl`+`Shift`+number. You can tap several numbers while you keep holding the keys.
- Only short taps count. Sliding one finger still moves the pointer, and two-finger swipes still change brightness and volume.
- While number mode is on, tap-to-click is paused so the taps do not click. It comes back as soon as you let go (and after a crash, at the next start).

**Lock:** hold `Ctrl`+`Shift` and tap with **two fingers**. The keypad gets a blue edge and stays on after you let go of the keys, so you can tap numbers without holding anything. Leave it with:

| Key | What happens |
|---|---|
| `Esc` | Leaves number mode. The app does not receive the `Esc` |
| `Enter` | The app receives `Enter` (for example to submit) and number mode ends |
| Two-finger tap | Toggles the lock off |

The lock also ends by itself after two minutes without a tap.

## How the window size hotkeys behave

`Alt`+`Up` makes the active window one step larger: 40%, 75%, 90%, 95% of the screen, then maximized. `Alt`+`Down` goes back one step. Nothing wraps around: `Alt`+`Up` on a maximized window and `Alt`+`Down` at 40% do nothing. Each press sends one resize, so window effects such as Compiz wobbly windows play once and smoothly. Terminals that resize in character steps are handled too.

## Cursor feel (optional)

`extras/trackpad` is a separate helper that changes only how the pointer follows your finger. It uses a smooth libinput custom acceleration curve: precise when you move slowly, and longer glides on fast swipes, closer to a MacBook trackpad. Tapping, clicking, gestures and scrolling are not changed.

```sh
install -m755 extras/trackpad ~/.local/bin/trackpad
trackpad mac          # also: mac-cepat (faster), mac-pelan (calmer), asli (libinput default), status
```

It applies the preset at once with `xinput` and keeps it in `/etc/X11/xorg.conf.d/41-trackpad-feel.conf` (it asks for `sudo` to write that file).

## Uninstall

```sh
pkill -x touchtamer
cd linux && sudo make uninstall
rm -f ~/.config/autostart/touchtamer.desktop
rm -rf ~/.config/touchtamer ~/.cache/touchtamer   # optional: settings and state
```

## Troubleshooting

- **Gestures do nothing, hotkeys work:** the touchpad was not found or cannot be read. Run `touchtamer --check-config` and check that your user can read `/dev/input/event*` (`ls -l /dev/input/`).
- **Brightness does not change:** logind needs a session and a backlight in `/sys/class/backlight`.
- **Scrolling stays off after a crash:** start TouchTamer again; it restores the saved scroll setting from `~/.cache/touchtamer/scroll-original`.
- **`Alt`+arrows do nothing:** another program already uses those keys. Free them, or turn the hotkeys off in the settings.

## Privacy

TouchTamer reads only touchpad positions and finger counts. It never logs keys, never stores what you do, and never connects to the internet.

## Build notes

The program is one GLib main loop: the touchpad, the X connection, PulseAudio and D-Bus are all watched as file descriptors, so it wakes only when something happens.

```
src/touchtamer.c  main loop, touchpad reader, hotkeys
src/config.c      settings file and log
src/gesture.c     gesture logic
src/hud.c         percentage panel (GTK3, created on first use)
src/level.c       brightness (logind) and volume (libpulse)
src/xctl.c        window move/resize and scroll pause (XInput2)
```

`make clean` removes the build output.
