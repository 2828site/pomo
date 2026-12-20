# Pomo

A focus timer for the Omarchy desktop: 25 minutes of focus, a 5-minute short break, and a 15-minute long break after every four focus sessions. The timer stops at the start of each new phase and sends a desktop notification, so you decide when the break begins.

![Pomo running a focus session](docs/screenshot.png)

It follows the theme (light or dark) and the Omarchy language live, keeps sharp or rounded corners to match Hyprland's window rounding, and scales its controls from the palette.

## Shortcuts

| Key | Action |
| --- | --- |
| `Space` | Start or pause the timer (or click the dial) |
| `S` | Skip to the next phase |
| `R` | Reset the current phase |
| `?` | Show or hide the shortcuts |
| `Q` | Quit |

The **Start / Pause** button does the same as `Space`, and **Skip** and **Reset** sit beside it. Four dots under the controls show how many focus sessions of the current cycle are done.

## Build and test

```bash
bin/build
bin/test
```

`bin/test` builds and runs the offscreen test suite: the timer's phases and cycle, notifications, the theme and language watchers, the translation catalogs, and the real QML window answering the keyboard.

## Install

```bash
cmake --install build --prefix ~/.local
```

This installs the `pomo` binary, its desktop entry, and its icon for the current user, so it appears in the app launcher (`Super + Space`).

## Translations

English, Arabic, Danish, German, Spanish, French, Brazilian Portuguese, Simplified Chinese, and Traditional Chinese ship in `src/i18n/`, each as a flat JSON catalog keyed by the English source text. The app follows Omarchy's language setting live and falls back to English for any missing string.

Desktop notifications use `notify-send`; if it is unavailable, the window says so rather than failing silently.

## License

Apache License 2.0. See [LICENSE](LICENSE).
