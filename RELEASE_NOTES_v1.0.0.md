# Chronos v1.0.0 — First public release

Chronos is a lightweight Windows desktop clock widget built with C++ and the native Win32 API.

**Maintainer:** [DamirkaChad](https://github.com/DamirkaChad)

## Included

- Local time displayed in `HH:MM` format.
- Date displayed using the Windows user locale.
- Borderless widget with a transparent colour-key background.
- Move the widget by dragging with the left mouse button.
- Right-click menu with an exit command.
- Native Win32/GDI implementation without a heavyweight UI framework.

## Requirements

- Windows 10 or later, 64-bit.

## Known limitations

This is the first minimal release. Customisation, optional seconds, Windows startup integration, and advanced desktop-layer integration are not included yet.

The project has a memory-use target of 5 MB or less, but this release does not claim that the target has been measured or achieved.

## Build from source

```bash
g++ main.cpp -o Chronos.exe -municode -mwindows -O1 -s -ffunction-sections -fdata-sections -Wl,--gc-sections -lgdi32 -luser32
```
