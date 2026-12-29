# Chronos

**A lightweight desktop clock widget for Windows, written in C++ using the native Win32 API (~0.1–0.3 MB RAM).**

Chronos is a small, borderless clock that displays the current local time and date on the Windows desktop. It is intentionally minimal, compiling into a tiny ~30 KB portable executable while avoiding Electron, .NET, browser runtimes, or heavyweight UI frameworks.

**Maintainer:** DamirkaChad

[Download the latest release](https://github.com) · [Source code](https://github.com)

## Features

- Displays the local time in `HH:MM` format and redraws only once per minute to keep idle CPU usage at 0%.
- Displays the localized date matching the selected interface language.
- Borderless window with a transparent colour-key background (`WS_EX_LAYERED`).
- **Native Settings Window:** Right-click the widget and select **Settings...** to pick any installed system font, adjust font sizes, and choose custom colors via the built-in Windows color palette.
- **Portable INI Storage:** Automatically saves your screen position and style settings to `config.ini` in the same directory as `Chronos.exe`, with a one-click **Reset** button to restore all defaults.
- **6 Built-in Languages:** English (default), Russian, Spanish, French, German, and Chinese.
- Drag the widget anywhere with the left mouse button.

## Visual & Performance Notes

- **Wallpaper Recommendation:** Because Chronos uses colour-key transparency (`LWA_COLORKEY`) with GDI font antialiasing, placing the widget over a **dark wallpaper** is strongly recommended. Pure white or very bright backgrounds can cause slight visual artifacts around font edges.
- **Memory Measurements:** In Windows Task Manager on the author's personal PC running **Windows 10**, Chronos uses **~0.1–0.3 MB of RAM** when idle. Actual memory usage may vary depending on your Windows version and build, display DPI scaling, active system fonts, and how Windows manages the process Working Set.

## Requirements

- Windows 10 or later.
- To build from source: [w64devkit](https://github.com) with `g++` available in its terminal.

## Download and run

1. Open the [Releases](https://github.com) page.
2. Download `Chronos.exe` from the release assets.
3. Run `Chronos.exe` (no installation required).

The widget can be moved by dragging it with the left mouse button. Right-click it to open **Settings...** or **Exit**.

## Build from source

1. Install or extract `w64devkit`.
2. Open the `w64devkit` terminal.
3. Change to the project directory (adjust the path if you cloned the repository somewhere else):
   ```bash
   cd "C:\Chronos"
   ```
4. Compile:
   ```bash
   g++ main.cpp -o Chronos.exe -municode -mwindows -O1 -s -ffunction-sections -fdata-sections -Wl,--gc-sections -lgdi32 -luser32 -lcomdlg32
   ```
5. Run `Chronos.exe` from the project directory.

You can clone the source with:

```bash
git clone https://github.com/DamirkaChad/Chronos.git
cd Chronos
```

## Project status

Chronos v1.0.2 includes full visual customization, persistent INI configuration, and multilingual support while keeping the binary size around 30 KB.

### Planned improvements

- Optional seconds display.
- Built-in "Start with Windows" toggle in settings.
- Improved integration with the desktop layer (preventing minimization on `Win + D`).

## Contributing

Issues and pull requests are welcome. For bug reports, please include your Windows version, steps to reproduce the issue, and (when useful) a screenshot.

## License

Chronos is distributed under the [MIT License](LICENSE).
