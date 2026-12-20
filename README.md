# Pomo

Pomo is a focus timer for the Omarchy desktop. It works in a 25-minute focus phase followed by a 5-minute short break, and a 15-minute long break comes after every four completed focus sessions. When a phase finishes, the timer pauses at the start of the next one and sends a desktop notification, so you decide when the break begins.

![Pomo running a focus session](docs/screenshot.png)

## Features

- **A simple rhythm.** Run one cycle at a time with **Start / Pause**, **Skip**, and **Reset**; the four dots under the controls show progress through the current focus cycle.
- **Native to Omarchy.** Pomo follows the active theme (light or dark, colors, and accent), Hyprland's window rounding, and Omarchy's language setting as they change, without a restart. Right-to-left languages mirror the window.
- **Keyboard first.** Everything is reachable from the keyboard, and `?` shows the shortcuts in the window.
- **Visible notifications.** Desktop notifications are sent through `notify-send`. If `notify-send` is missing or fails, the window says so instead of failing silently.

## Keyboard

| Key | Action |
| --- | --- |
| `Space` | Start or pause the timer (or click the dial) |
| `S` | Skip to the next phase |
| `R` | Reset the current phase |
| `?` | Show or hide the shortcuts |
| `Q` | Quit |

The **Start / Pause** button does the same as `Space`, and **Skip** and **Reset** sit beside it. Hovering the dial shows a pointer and clicking it starts or pauses the timer too.

Skipping from focus goes straight to a short break without counting the focus session; skipping a break returns to focus. The cycle's completed focus count resets when a long break ends or is skipped.

## Build and test

Pomo is C++ and Qt Quick, built with CMake. It needs Qt 6 (Core, Gui, Network, Qml, Quick, QuickControls2, DBus, and Test), CMake 3.21 or newer, and a C++17 compiler; on Omarchy these are already installed.

```bash
bin/build
bin/test
```

`bin/build` creates `build/pomo`. `bin/test` builds the app and runs the offscreen test suite: the timer's phases and cycle, notifications, the theme and language watchers, the translation catalogs, and the real QML window answering the keyboard.

## Install

```bash
cmake --install build --prefix ~/.local
```

This installs the `pomo` binary, its desktop entry, its icon, and its license for the current user, so it appears in the app launcher (`Super + Space`).

## Translations

English, Arabic, Danish, German, Spanish, French, Brazilian Portuguese, Simplified Chinese, and Traditional Chinese ship in `src/i18n/`, each as a flat JSON catalog keyed by the English source text. The app follows Omarchy's language setting live and falls back to English for any missing string. Counts and the cycle text use the language's plural rules, and numbers use Omarchy's locale for that language.

## License

Apache License 2.0. See [LICENSE](LICENSE).
