# Articulus C++ Assignment - Circle Rasterization and Best-Fit Circle

Two small OpenGL/GLUT programs on a 20 x 20 grid of points, plus the geometry code behind them.

| Program | What it does |
|---|---|
| **Problem 1 - Circle rasterization** | Press and drag the left mouse button to draw a circle. The grid points that best represent it turn blue. |
| **Problem 2 - Best-fit circle** | Click grid points to select them, press **G** and the least-squares circle through them is drawn. |

![Problem 1](docs/problem1.png)
![Problem 2](docs/problem2.png)

## Controls

**Problem 1**: left-press = circle center (exact position, not snapped), drag = radius, release = rasterize. A new press resets the previous result. `ESC` quits.

**Problem 2**: click a point to select it (blue), click again to deselect (gray). `G` = fit circle, `C` = clear grid, `ESC` quits.

Drawn in Problem 1: original circle (thick blue), inner and outer circles (thin red), selected points (blue), other points (gray).

## Files

| File | Purpose |
|---|---|
| `Problem1_main.cpp` | Program 1: window, mouse and keyboard handling, drawing |
| `Problem2_main.cpp` | Program 2: window, mouse and keyboard handling, drawing |
| `GridModel.h/.cpp` | The 20 x 20 grid: point positions, selection state, nearest-point lookup, grid/canvas coordinate conversion |
| `CircleRasterizer.h/.cpp` | Problem 1 math: which grid points represent the circle, inner/outer radii |
| `CircleFitter.h/.cpp` | Problem 2 math: least-squares circle fit with input validation |
| `Geometry.h` | `Point2D` and distance helper |
| `DrawUtils.h` | Small OpenGL helpers (point, circle with line width, text) |
| `tests.cpp` | Console tests for all the math (no window needed) |
| `CMakeLists.txt` | Build file |

The math modules (`GridModel`, `CircleRasterizer`, `CircleFitter`) contain no OpenGL calls. Only the two `*_main.cpp` files and `DrawUtils.h` draw anything.

## Algorithms

### Problem 1 - which points are "on" the circle
For every grid point, distance `d` to the exact center and radial error `e = |d - r|`. A point is selected when `e <= tolerance`, with the tolerance set to **half the grid spacing**. This gives a ring one grid spacing wide: no gaps, and the interior is not filled.

**Inner / outer circles:** both use the original center. Inner radius = minimum `d` among the selected points, outer radius = maximum `d`. If no point is selected (for example a zero-radius click) nothing is drawn.

### Problem 2 - best-fit circle
Circle equation `x^2 + y^2 + A x + B y + C = 0`. Minimizing the squared residuals gives a 3 x 3 normal-equation system, solved by Gaussian elimination with partial pivoting. Then `center = (-A/2, -B/2)` and `r = sqrt((A^2 + B^2)/4 - C)`.

Points are shifted to their centroid and scaled before solving, which keeps the system well conditioned.

**Invalid input handling:**

| Input | Result |
|---|---|
| No points | "No points selected." |
| Fewer than 3 distinct points (including repeats) | "Need at least 3 distinct points." |
| Collinear points | rejected (singular system) |
| Nearly collinear points | rejected as unstable (non-positive r^2, non-finite values, or huge radius) |

## Build and run

### Windows (Visual Studio)
1. Install **Visual Studio** (Community is free) with the **Desktop development with C++** workload.
2. Get GLUT. The simplest route is vcpkg: `vcpkg install freeglut:x64-windows`, then `vcpkg integrate install`.
3. Create a new empty C++ console project. Add all `.cpp` files **except** `tests.cpp`, and exactly one of `Problem1_main.cpp` / `Problem2_main.cpp`. Make two projects, one per problem.
4. Build and run. Keep `freeglut.dll` next to the `.exe`.

To use the company-supplied starter project instead, copy the shared files in and call the `Canvas` point/circle helpers where `DrawUtils.h` is used.

### Windows (MSYS2, command line)
In an MSYS2 UCRT64 shell:
```
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
g++ -std=c++11 Problem1_main.cpp GridModel.cpp CircleRasterizer.cpp -o Problem1.exe -lfreeglut -lopengl32 -lglu32
g++ -std=c++11 Problem2_main.cpp GridModel.cpp CircleFitter.cpp -o Problem2.exe -lfreeglut -lopengl32 -lglu32
```

### Linux
```
sudo apt install freeglut3-dev cmake g++
cmake -S . -B build && cmake --build build
./build/Problem1
./build/Problem2
./build/tests
```

### macOS
Uses the built-in GLUT framework (deprecated but present). Configure with CMake as above.

## Tests
`tests` checks the grid (400 points, none selected), nearest-point picking, zero and empty cases, an exact circle fit (error below 1e-6), a 3-4-5 triangle circle, and all invalid-input cases.

## Verified
Built and run on Linux with freeglut. Both programs were driven with simulated mouse and keyboard input and the screenshots above come from those runs. The Windows build steps follow the standard freeglut setup but were not run on a Windows machine.
