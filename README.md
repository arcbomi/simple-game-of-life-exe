# Game of Life (2021)

Simple Game of Life demo in C++ using Raylib. Built with CMake. Supports GUI and headless (CLI) modes. 

![game preview](game.png)

Clone
-----
```powershell
cd <your-target-directory>
git clone <repository-url>
cd Game-of-Life
```

Prerequisites (Windows)
-----------------------
- Visual Studio 2022 (or Build Tools) with C++ workload
- PowerShell
- scoop (optional) and vcpkg

Install vcpkg (via scoop) and Raylib
-----------------------------------
```powershell
# Install scoop (if needed)
Set-ExecutionPolicy RemoteSigned -Scope CurrentUser -Force
iwr -useb get.scoop.sh | iex

# Install required tools and vcpkg
scoop install git cmake
scoop install vcpkg

# Install raylib (example triplet: x64-windows)
& "$env:USERPROFILE\scoop\apps\vcpkg\current\vcpkg.exe" install raylib:x64-windows
```

Build (PowerShell)
------------------
```powershell
# (Optional) remove old build cache
Remove-Item -Recurse -Force .\build -ErrorAction SilentlyContinue

# Configure (use vcpkg toolchain)
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:USERPROFILE\scoop\apps\vcpkg\current\scripts\buildsystems\vcpkg.cmake"

# Build
cmake --build build --config Debug --target GameOfLife
```

Run
---
```powershell
# From repo root
.\run.cmd
```

Command-line options
--------------------
The program accepts CLI flags; see `src/cli.cpp` for details (e.g. `--no-gui`).

Troubleshooting
---------------
- If CMake cannot find `raylib`, set `CMAKE_PREFIX_PATH` to the vcpkg installed folder:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:USERPROFILE\scoop\apps\vcpkg\current\scripts\buildsystems\vcpkg.cmake" -DCMAKE_PREFIX_PATH="$env:USERPROFILE\scoop\apps\vcpkg\installed\x64-windows"
cmake --build build --config Debug --target GameOfLife
```

That's it — the build should produce `build\Debug\GameOfLife.exe`.







