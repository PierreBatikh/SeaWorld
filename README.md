# Kamp Koral CG Project

## Requirements

- CMake 3.20 or newer
- A C++17 compiler (GCC/Clang on Linux or Visual Studio 2019+ on Windows)
- GLFW 3.3 or newer
- OpenGL and GLU development libraries (the Windows SDK provides the system OpenGL libraries)

On Debian/Ubuntu, install the compiler and graphics dependencies with:

```sh
sudo apt update
sudo apt install build-essential cmake libglfw3-dev libgl1-mesa-dev libglu1-mesa-dev
```

On Windows, install the Visual Studio **Desktop development with C++** workload and a Windows SDK. Install GLFW using vcpkg, then use its CMake toolchain file when configuring:

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat
C:\vcpkg\vcpkg.exe install glfw3
```

## Configure, build, and run

Run the matching configure command from the repository root, then build and run.

Linux:
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
cmake --build build --config Release --target run
```

Windows (adjust the vcpkg path if needed):
```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
cmake --build build --config Release --target run
```

`run` builds the program, copies `assets/` next to the executable, and launches it with the build directory as its working directory. To build without launching, omit `--target run`.

## Adding classes

Put new `.cpp` and header files under `src/` (including subdirectories) or implementation `.cpp` files under `include/`. CMake recursively discovers source files in both locations and reconfigures when they are added, so no source list needs manual updating. Keep runtime files in `assets/`; they are copied whenever the `copy_assets` or `run` target is built.
