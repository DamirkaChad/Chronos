# Chronos

**An ultra-lightweight desktop clock widget for Windows, built in pure C++ with the native Win32 API (~0.1–0.3 MB RAM).**

Chronos is a minimalist, borderless clock that shows the current local time and date right on your desktop. It avoids heavy frameworks like Electron or .NET, compiling into a tiny ~30 KB executable with zero background bloat.

**Maintainer:** DamirkaChad

## Features

- Displays local time (`HH:MM`) and localized date on a transparent, borderless window (`WS_EX_LAYERED`).
- **Native Settings Window (Right-Click):** Pick any installed system font, adjust text sizes, and choose custom colors via the built-in Windows color palette.
- **Portable INI Storage:** Automatically saves your screen position and style preferences to `config.ini` next to `Chronos.exe`, with a one-click **Reset** button to restore defaults.
- **6 Built-in Languages:** English (default), Russian, Spanish, French, German, and Chinese.
- Drag the widget anywhere with the left mouse button.

## Visual & Performance Notes

- **Wallpaper Recommendation:** Because the widget uses color-key transparency (`LWA_COLORKEY`) with GDI font antialiasing, placing the clock over a **dark wallpaper** is strongly recommended. Pure white or very bright backgrounds can cause slight edge artifacts around the font glyphs.
- **Memory Measurements:** The **~0.1–0.3 MB RAM** (and 0% idle CPU) figure was measured in Windows Task Manager on the author's personal **Windows 10** PC. Actual RAM usage may vary slightly depending on your Windows version/build, display scaling (DPI), active fonts, and how Windows trims the process Working Set.

## Download & Run

1. Download `Chronos.exe` from the [Releases](https://github.com) page.
2. Run `Chronos.exe` (no installation required).
3. Drag with the **left mouse button** to position it, or **right-click** to open **Settings...** / **Exit**.

## Build from Source

Compile `main.cpp` using `g++` via `w64devkit`:

```bash
g++ main.cpp -o Chronos.exe -municode -mwindows -O1 -s -ffunction-sections -fdata-sections -Wl,--gc-sections -lgdi32 -luser32 -lcomdlg32
```

## License

MIT License
