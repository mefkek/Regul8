# Regul8

> /ᐠ > ˕ <マ ₊˚⊹♡
> NUCELO-F756ZG DC motor speed regulator, with C++ desktop interface

![Status](https://img.shields.io/badge/Status-setup-blue)
![Board](https://img.shields.io/badge/Board-NUCLEO--F756ZG-blue)
![Code](https://img.shields.io/badge/Code-C-blue)

## Layout ᓚᘏᗢ

| Path       | Content                                        |
| ---------- | ---------------------------------------------- |
| `.`        | Firmware (STM32CubeMX)                         |
| `desktop/` | Destop application                             |
| `common/`  | Portable C code shared by firmware and desktop |
| `docs/`    | Documentationa and sepcification               |

## Requirements 𖾕𖾝꙼ᩚ𛲕𖾟

- CMake
- STM32 Software: Serial Drivers, Programmer, CubeMX etc.
- C++ 20 compatible compiler ad OpenGL for desktop

## Build 𖾕𖾝𖽙𖾟

The build process is designed for the STM32 VS Code extensions.
Useful CMake flags include:

```bash
-DREGUL8_NO_BUILD_FIRMWARE=ON   # Disables the firmware build
-DREGUL8_NO_BUILD_DESKTOP=ON    # Disables the desktop app build
-DREGUL8_NO_BUILD_DOCS=ON       # Disables documentation build
```