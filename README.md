# Chronos

**A lightweight desktop clock widget for Windows, written in C++ using the native Win32 API.**

Chronos is a small, borderless clock that displays the current local time and date on the Windows desktop. It is an early, intentionally minimal project focused on keeping the implementation simple and avoiding heavyweight UI frameworks.

**Maintainer:** [DamirkaChad](https://github.com/DamirkaChad)

[Download the latest release](https://github.com/DamirkaChad/Chronos/releases/latest) · [Source code](https://github.com/DamirkaChad/Chronos)

## Features

- Displays the local time in `HH:MM` format.
- Displays the date using the current Windows user locale.
- Borderless window with a transparent colour-key background.
- Drag the widget with the left mouse button.
- Right-click the widget and choose **Выход** (Exit) to close it.
- Uses Win32 and GDI; no Electron, browser runtime, or third-party UI framework.

## Requirements

- Windows 10 or later (64-bit build).
- To build from source: [w64devkit](https://github.com/skeeto/w64devkit) with `g++` available in its terminal.

## Download and run

1. Open the [Releases page](https://github.com/DamirkaChad/Chronos/releases).
2. Download `Chronos.exe` from the release assets.
3. Run `Chronos.exe`.

The widget can be moved by dragging it with the left mouse button. Right-click it to open the exit menu.

## Build from source

1. Install or extract w64devkit.
2. Open the w64devkit terminal.
3. Change to the project directory (adjust the path if you cloned the repository somewhere else):

   ```bash
   cd /c/Chronos
   ```

4. Compile:

   ```bash
   g++ main.cpp -o Chronos.exe -municode -mwindows -O1 -s -ffunction-sections -fdata-sections -Wl,--gc-sections -lgdi32 -luser32
   ```

5. Run `Chronos.exe` from the project directory.

You can clone the source with:

```bash
git clone https://github.com/DamirkaChad/Chronos.git
cd Chronos
```

## Project status

Chronos is currently a small first release. Its current feature set is deliberately limited to displaying and moving the clock widget.

The project aims to keep memory usage very low, with a target of **5 MB or less**. This target has **not yet been verified with a documented measurement**, so actual memory usage may vary by Windows version and measurement method. Please do not treat the target as a benchmark result.

### Planned improvements

- User settings for font, size, colour, and position.
- Optional seconds display.
- Start with Windows.
- Improved integration with the desktop layer.
- Memory and idle-CPU measurements on supported Windows systems.

## Contributing

Issues and pull requests are welcome. For bug reports, please include your Windows version, steps to reproduce the issue, and (when useful) a screenshot.

## License

Chronos is distributed under the [MIT License](LICENSE).
