# FarmGame

Small SFML game project with:

- `main.cpp`
- `CMakeLists.txt`
- automatic SFML download through CMake `FetchContent`
- texture assets in `Textures/`

## Requirements

- Visual Studio 2022 with the "Desktop development with C++" workload, or another C++17 compiler
- CMake 3.22 or newer
- a C++17 compiler
- Git

On Linux, SFML also needs system packages. The official SFML docs recommend installing the required development packages first.

## Build

From the project root:

```bash
cmake -S . -B build
cmake --build build
```

## Open in Visual Studio on Windows 11

1. Install Visual Studio 2022.
2. In the Visual Studio Installer, enable **Desktop development with C++** and make sure the CMake tools are installed.
3. Install Git and make sure it is available from the command line.
4. Open Visual Studio, choose **Open a local folder**, and select this project folder.
5. Wait for CMake configure to finish. The first configure/build downloads SFML from GitHub, so internet access is required.
6. Select the `FarmGame` target and press **F5**.

## Run

On macOS or Linux:

```bash
./build/bin/FarmGame
```

On Windows:

```powershell
.\build\bin\Debug\FarmGame.exe
```

## Notes

- SFML is fetched from `https://github.com/SFML/SFML.git`
- This template is pinned to SFML `3.1.0`
- The `Textures` folder is copied next to the executable after each build so the game can find its image files from Visual Studio.
- To use more SFML modules later, add them in `target_link_libraries(...)`

## References

- SFML CMake template tutorial: https://www.sfml-dev.org/tutorials/3.0/getting-started/cmake/
- Official SFML CMake template repo: https://github.com/SFML/cmake-sfml-project
