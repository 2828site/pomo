# Pomo

Pomo is a standalone desktop focus timer for Omarchy, built with C++ and Qt Quick. It starts paused at a 25-minute focus phase, follows it with a 5-minute short break, and gives a 15-minute long break after every four completed focus sessions. When a phase finishes, Pomo pauses at the start of the next one and sends a desktop notification, so you choose when to continue.

![Pomo running a focus session](docs/screenshot.png)

## How the timer works

- **Phases.** Focus is 25 minutes, a short break is 5 minutes, and a long break is 15 minutes. The cycle length is four completed focus sessions. Finishing a focus session advances to a short break, or to a long break on the fourth completion. Finishing any break returns to focus; finishing the long break also resets the completed-session count.
- **Starting and pausing.** `Space`, the **Start / Pause** button, or clicking the dial starts and pauses the timer. Pausing keeps the time already elapsed; the next phase always waits paused at its full duration.
- **Skipping.** `S` moves on without sending a notification. Skipping a focus session does not count it as completed (it goes to a short break); skipping a break returns to focus, and skipping a long break also resets the cycle count.
- **Resetting.** `R` returns the current phase to its full duration and stops the timer.
- **Progress display.** A ring fills as the current phase elapses: accent color for focus, green for a short break, and blue for a long break. Inside it are the countdown and a status label (`Ready`, `Running`, or `Paused`). Four dots under the controls fill for completed focus sessions, with a localized `1 of 4 done`-style count beneath them.
- **Notifications.** When a phase completes naturally, Pomo runs `notify-send` with the app name `Pomo` and icon `pomo`. Focus completion announces `Focus session complete` with `Time for a short break.` or `Time for a long break.`; a break completion announces `Break complete` with `Time to focus.` If `notify-send` is not found, the window says so from startup. If a notification fails, the window reports it and clears the message after a later notification succeeds.

## Keyboard

| Key | Action |
| --- | --- |
| `Space` | Start or pause the timer |
| `S` | Skip to the next phase |
| `R` | Reset the current phase |
| `?` | Show or hide the shortcuts |
| `Q` | Quit Pomo |

The **Skip** and **Reset** buttons sit beside **Start / Pause**. Clicking the dial also starts or pauses the timer.

## Omarchy integration

- **Theme.** Pomo watches Omarchy's active theme colors (`~/.local/state/omarchy/current/theme/colors.toml`) and switches light/dark Material styling, background, foreground, accent, and supporting colors live. It accepts older theme color names, detects light themes from the theme mode or background luminance, and falls back to a dark Omarchy-style palette outside Omarchy.
- **Window rounding.** Corner radius follows Hyprland's `decoration:rounding`, queried with `hyprctl` and refreshed when Hyprland reloads its configuration. Without Hyprland the corners are sharp. Button caption color is chosen black or white for contrast against the accent.
- **Language.** Pomo watches `~/.config/omarchy/language` and changes language without restarting. It uses Omarchy's locale registry when available, or Qt's locale otherwise, so numbers and right-to-left layout follow the selected language. Missing translations fall back through the base language to English.
- **Notifications.** Desktop notifications depend on `notify-send` being present on `PATH`.

## Build and test

Pomo needs CMake 3.21 or newer, a C++17 compiler, and Qt 6 with the Core, Gui, Network, Qml, Quick, QuickControls2, DBus, and Test modules. On Omarchy these are already provided; the package's dependency list lives in `omarchy-pkgs`.

```bash
bin/build          # configures Release and builds build/pomo
./build/pomo       # run from the build tree

bin/test           # builds, then runs the tests offscreen
bin/test -V        # pass ctest arguments through, e.g. verbose output
```

The offscreen test suite covers the timer phases, cycle, skipping, resetting, and notifications (using a fake notifier); theme parsing, fallback, and Hyprland rounding updates; language loading, fallbacks, and plural forms; translation catalog completeness; and the real QML window responding to keyboard shortcuts.

CI runs the build and tests in an Arch Linux container on pushes to `main`/`master` and on pull requests.

## Install

```bash
cmake --install build --prefix ~/.local
```

This installs:

- the `pomo` binary
- a `pomo.desktop` entry with localized comments, so Pomo appears in the app launcher
- `pomo.svg` under the hicolor scalable icon theme
- the license under `share/licenses/pomo`

The application sets its desktop file name to `pomo`, so the compositor and launcher associate the window with the installed icon and entry. A compiled-in copy of the icon is used when running from the build tree and needs Qt's SVG icon engine.

## Translations

Catalogs in `src/i18n/` are compiled into the binary as flat JSON keyed by the English source text, with plural forms stored by CLDR category. Pomo ships English, Arabic, Danish, German, Spanish, French, Brazilian Portuguese, Simplified Chinese, and Traditional Chinese.

## License

Apache License 2.0. See [LICENSE](LICENSE).
