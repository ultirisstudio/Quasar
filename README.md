# Quasar

[![Windows](https://github.com/ultirisstudio/Quasar/actions/workflows/windows.yml/badge.svg)](https://github.com/ultirisstudio/Quasar/actions/workflows/windows.yml)
[![Linux](https://github.com/ultirisstudio/Quasar/actions/workflows/linux.yml/badge.svg)](https://github.com/ultirisstudio/Quasar/actions/workflows/linux.yml)
[![Static analysis](https://github.com/ultirisstudio/Quasar/actions/workflows/clang-tidy.yml/badge.svg)](https://github.com/ultirisstudio/Quasar/actions/workflows/clang-tidy.yml)
[![Format](https://github.com/ultirisstudio/Quasar/actions/workflows/format.yml/badge.svg)](https://github.com/ultirisstudio/Quasar/actions/workflows/format.yml)
[![Documentation](https://github.com/ultirisstudio/Quasar/actions/workflows/docs.yml/badge.svg)](https://ultirisstudio.github.io/Quasar/)

![Header files](https://img.shields.io/endpoint?url=https://ultirisstudio.github.io/Quasar/badges/headers.json)
![Source files](https://img.shields.io/endpoint?url=https://ultirisstudio.github.io/Quasar/badges/sources.json)
![Lines of code](https://img.shields.io/endpoint?url=https://ultirisstudio.github.io/Quasar/badges/lines.json)
![Unit tests](https://img.shields.io/endpoint?url=https://ultirisstudio.github.io/Quasar/badges/tests.json)
[![Line coverage](https://img.shields.io/endpoint?url=https://ultirisstudio.github.io/Quasar/badges/coverage-lines.json)](https://ultirisstudio.github.io/Quasar/coverage/)
[![Function coverage](https://img.shields.io/endpoint?url=https://ultirisstudio.github.io/Quasar/badges/coverage-functions.json)](https://ultirisstudio.github.io/Quasar/coverage/)
[![Condition coverage](https://img.shields.io/endpoint?url=https://ultirisstudio.github.io/Quasar/badges/coverage-conditions.json)](https://ultirisstudio.github.io/Quasar/coverage/)

A cross-platform 3D engine written in C++20. It uses OpenGL 4.5 for rendering, EnTT for its entity component system and Dear ImGui for the interface.

The API reference is published at https://ultirisstudio.github.io/Quasar/, and the coverage of the unit tests at https://ultirisstudio.github.io/Quasar/coverage/.

## Platforms

| Platform | Compiler |
|---|---|
| Windows 10/11 x64 | MSVC (Visual Studio 2022 or later) |
| Linux x64 | GCC 13 or later, Clang 18 or later |

## Requirements

- Git
- CMake 3.28 or later
- On Windows: Visual Studio 2022 or later, with the "Desktop development with C++" workload. Visual Studio Code with the CMake Tools extension also works.
- On Linux: Ninja and the development packages used by SDL3 and OpenGL. On Ubuntu:

```sh
sudo apt install ninja-build pkg-config libx11-dev libxrandr-dev libxcursor-dev libxi-dev \
    libxext-dev libxfixes-dev libxss-dev libxtst-dev libwayland-dev libxkbcommon-dev wayland-protocols \
    libdecor-0-dev libegl-dev libudev-dev libdbus-1-dev libgl1-mesa-dev
```

## Build

The dependencies are Git submodules, so clone with `--recursive`:

```sh
git clone --recursive https://github.com/ultirisstudio/Quasar.git
cd Quasar
```

If you already cloned without it, run `git submodule update --init --recursive`.

Then configure and build with a preset:

```sh
cmake --preset windows-debug
cmake --build --preset windows-debug
```

| Preset | Platform |
|---|---|
| `windows-debug`, `windows-release` | Windows, MSVC |
| `linux-gcc-debug`, `linux-gcc-release` | Linux, GCC |
| `linux-clang-debug`, `linux-clang-release` | Linux, Clang |

The programs are in `build/<preset>/bin/<Debug or Release>/`. `QuasarSandbox` is the demo application of the engine.

## Tests

```sh
ctest --preset windows-debug
```

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).

## License

Quasar is licensed under the [Apache License 2.0](LICENSE).
