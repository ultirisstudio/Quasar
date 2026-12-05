# Contributing to Quasar

Read the [README](README.md) first to build the project and run the tests.

## How to contribute

1. Open an issue that describes the bug or the change you propose: what happens, what you expected, and how to
   reproduce it for a bug. Wait for a maintainer to agree on the change before you write a large one.
2. Fork the repository and create a branch from `master`.
3. Open a pull request that links the issue (`Closes #123`), with the checks below passing.

A maintainer reviews every pull request. It is merged as a single commit, named after its title.

## Before you push

Every pull request must pass these checks. Run them locally first:

| Check | Command |
|---|---|
| Build | `cmake --build --preset <preset>` |
| Unit tests | `ctest --preset <preset>` |
| Formatting | `clang-format --dry-run --Werror <file>` |
| Static analysis | `run-clang-tidy -p build/<preset> '/(engine\|sandbox\|tests)/src/'` |
| Documentation | `doxygen docs/Doxyfile` |

Warnings are treated as errors. The CI builds and tests on Windows with MSVC (Release and AddressSanitizer) and on
Linux with GCC (Release) and Clang (AddressSanitizer and UndefinedBehaviorSanitizer), so code that builds on your
machine can still fail on another compiler.

## Sanitizers

The sanitizers add checks to a program while it runs. The program stops with a report on the first memory error,
undefined behavior or data race, and lists the memory leaks when it exits. The CI runs the unit tests with them.

| Preset | Checks |
|---|---|
| `windows-asan` | Memory errors |
| `linux-gcc-asan`, `linux-clang-asan` | Memory errors, memory leaks and undefined behavior |
| `linux-gcc-tsan`, `linux-clang-tsan` | Data races and undefined behavior |

For example, on Linux:

```sh
cmake --preset linux-clang-asan
cmake --build --preset linux-clang-asan
ctest --preset linux-clang-asan
build/linux-clang-asan/bin/Debug/QuasarTests
```

On Linux, if a program stops at startup with an error about memory mappings, run `sudo sysctl vm.mmap_rnd_bits=28`.

## Code style

The formatting is defined in `.clang-format`. Use clang-format 18, like the CI (`pip install clang-format==18.1.8`),
and format the files you change with `clang-format -i <file>` or with format on save in your editor.

- All engine code is in the `Quasar` namespace.
- Types and functions use PascalCase. Members start with `m_`, static members with `s_`.
- Public headers go in `engine/include/quasar/`, source files in `engine/src/`, in the folder of their area (see
  below). Include engine headers with `#include <quasar/...>`, and private headers of `engine/src/` with their folder,
  for example `#include <renderer/api/GraphicsContextFactory.h>`.
- Only the code of `platform/<api>` may use a graphics API, such as OpenGL, glad or the ImGui renderer backend of
  that API. The rest of the engine uses the interfaces of the `renderer/api` folder, so that another API can be added
  without changing it.
- New engine files must be added to `target_sources` in `engine/CMakeLists.txt`.
- Errors are reported with `std::optional` or `bool`, and a `QUASAR_ENGINE_ERROR` message. Do not throw exceptions.

The engine is split in folders, with the same names in `engine/include/quasar/` and `engine/src/`:

| Folder | Content |
|---|---|
| `asset` | The asset handles, the registry of the assets of a project, the material files, the models and the asset manager |
| `core` | The application, its layers and its window, the entry point, and the base macros and types |
| `events` | The events and their dispatcher |
| `imgui` | The ImGui layer, its theme, and the widgets that show the performance and change the graphics settings |
| `input` | The keyboard, the mouse and the gamepads, with their codes and the `Input` functions |
| `io` | Files, paths and the folders of the application |
| `localization` | The translated texts and their layout |
| `log` | The engine and application loggers |
| `platform` | The code of each graphics API, in `platform/<api>`, such as `platform/opengl` |
| `renderer` | The Renderer, the cameras, the colors, the images and the frame profiler |
| `renderer/api` | The interfaces that do not depend on a graphics API, such as `GraphicsContext`, `Shader` and `Texture2D` |
| `renderer/effects` | The fullscreen passes, the ambient occlusion and the post-processing, such as the bloom and the tone mapping |
| `renderer/lighting` | The lights, the shadows and the environments that light a scene |
| `renderer/material` | The materials, their pipelines and the textures that they read |
| `renderer/mesh` | The meshes and the primitive shapes |
| `scene` | The scenes, their entities and components, and the SceneRenderer that draws them |
| `time` | Timers and the duration of a frame |

## Static analysis

clang-tidy 18 reads the code without running it and reports bugs and risky code, such as a use after `std::move`, an
empty `std::optional` that is read, or a name that does not follow the code style. The checks are listed in
`.clang-tidy`, and `tests/.clang-tidy` changes a few of them for the tests. Every report is an error.

In a pull request, the CI only checks the source files that the changes affect: the changed files and the files that
include a changed file. To check the same files before pushing, pass the list of
`.github/scripts/affected_translation_units.py --build build/linux-clang-debug --base origin/master` to `run-clang-tidy`.

When a report is wrong for one line, explain why in a comment, then silence it for that line only:

```cpp
// The only application, reached from anywhere with Application::Get()
// NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables)
Application* s_Instance = nullptr;
```

## Tests

Tests use [doctest](https://github.com/doctest/doctest) and live in `tests/src/`, one file per class, in the folder of
the engine area that they test, for example `tests/src/core/UUIDTests.cpp` or
`tests/src/renderer/lighting/OpenGLEnvironmentTests.cpp`. The tests that need an OpenGL context start with `OpenGL`,
and the tests of the OpenGL classes themselves are in `tests/src/platform/opengl/`. New files are found automatically after the next CMake configure.

Each `TEST_CASE` becomes its own CTest test, so its name must not contain a comma or `*`. Write it as a short
sentence: `TEST_CASE("A default UUID is invalid")`.

### Coverage

The "Measure the test coverage" job of the Documentation workflow measures which code of `engine/` the unit tests
run, on Linux with GCC 14: lines, functions and conditions (each part of `a && b` seen both true and false). The badge
shows the conditions, because the branches counted by GCC also include the ones the compiler adds. The summary of each
run gives the three percentages, and the `coverage` artifact holds the line-by-line report. The report of `master` is
published at https://ultirisstudio.github.io/Quasar/coverage/.

Not measured: `engine/src/core/EntryPoint.cpp`, which only the programs run; the conditions of `QUASAR_ENGINE_ASSERT`,
which a test cannot make fail; and the conditions GCC puts on closing braces for its own cleanup code. A template line
counts as run when any of its instances runs it.

To measure it locally, install GCC 14 (`sudo apt install g++-14`) and [gcovr](https://gcovr.com) (`pipx install gcovr`),
then run from the repository root. `cleandead` and the first `find` remove files left by moved or deleted sources,
because gcovr fails on them:

```sh
cmake --preset linux-gcc-coverage
cmake --build --preset linux-gcc-coverage
ninja -C build/linux-gcc-coverage -t cleandead
find build/linux-gcc-coverage -name '*.gcno' -exec sh -c 'for file; do [ -e "${file%.gcno}.o" ] || rm "$file"; done' sh {} +
find build/linux-gcc-coverage -name '*.gcda' -delete
xvfb-run -a -s "-screen 0 1280x1024x24 -noreset" ctest --preset linux-gcc-coverage
mkdir -p build/coverage && gcovr --html-nested build/coverage/index.html --print-summary
```

## Documentation

The API reference is generated by Doxygen from the headers in `engine/include`. Every public element must be
documented, or the "Check documentation" job fails.

```cpp
/// \file
/// \brief Functions to read a whole file from the disk.
/// \author Kurogenshi
/// \date 2026-10-19

/// @brief Reads a whole binary file, byte for byte.
/// @param path Path of the file to read.
/// @return The bytes of the file, or no value if it cannot be read.
std::optional<std::vector<std::byte>> ReadBinaryFile(const std::filesystem::path& path);
```

- Each header starts with a `\file` comment.
- Each class, function, alias and macro has a `///` comment just before it.
- Fill in every `@param` and `@return`, or leave them out. An empty tag shows an empty section on the site.
- A line without `///` ends the comment, so separate paragraphs with an empty `///` line.
- Put code between backticks, for example `` `#ifdef` ``. Otherwise Doxygen can read it as a command.
- A macro defined differently per platform or build type is documented once with `/// \def NAME`, placed before the
  `#ifdef`.
- Private members and `.cpp` files use normal `//` comments.

To check the documentation locally, install Doxygen 1.18.0 and run from the repository root (the `build` folder
must exist):

```sh
git submodule update --init external/doxygen-awesome-css
doxygen docs/Doxyfile
```

It must print nothing. The site is generated in `build/docs/html/index.html`.
