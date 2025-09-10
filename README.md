# C++ Route Planner

A simple C++ implementation of the A* pathfinding algorithm for route planning on a 2D grid with obstacles.

## Features

- Implements the A* pathfinding algorithm with Euclidean distance heuristic
- Supports 8-directional movement (including diagonals)
- Interactive command-line interface for setting start and end points
- Visual grid display showing obstacles and the calculated path
- Input validation for coordinates

## Prerequisites

- C++17 compatible compiler (g++ or MSVC)
- CMake (optional, for building with CMake)

## Building the Project

### Using g++ directly:

```bash
g++ -std=c++17 -I. src/main.cpp src/route_planner.cpp -o route_planner.exe
```

### Using CMake:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

The executable will be created as `route_planner.exe` (Windows) or `route_planner` (Linux/macOS).

## How to Use

1. Run the program:
   ```
   .\route_planner.exe
   ```

2. When prompted, enter the start coordinates (x y) between 0 and 9:
   ```
   Enter start coordinates (x y, 0-9): 0 0
   ```

3. Then, enter the end coordinates (x y) between 0 and 9:
   ```
   Enter end coordinates (x y, 0-9): 9 9
   ```

4. The program will display:
   - A grid where:
     - `.` represents free space
     - `#` represents obstacles
     - The path is shown as a series of connected points
   - The coordinates of the path from start to end

## Example Output

```
=== Route Planner Demo ===
Enter start coordinates (x y, 0-9): 0 0
Enter end coordinates (x y, 0-9): 9 9

Start: (0, 0)
End: (9, 9)

Grid (X: Obstacle, .: Free space):
    0  1  2  3  4  5  6  7  8  9 
  +--+--+--+--+--+--+--+--+--+--+
0 | .  .  .  .  .  .  .  .  .  . | 0
1 | .  #  .  #  .  #  .  #  .  . | 1
2 | .  #  .  #  .  #  .  #  .  . | 2
3 | .  .  #  #  .  #  .  #  .  . | 3
4 | .  .  #  #  .  #  .  #  .  . | 4
5 | .  .  #  #  .  #  .  #  .  . | 5
6 | .  .  #  #  .  #  .  #  .  . | 6
7 | .  .  #  #  .  #  .  #  .  . | 7
8 | .  .  #  #  .  #  .  #  .  . | 8
9 | .  .  .  #  #  #  #  #  #  . | 9
  +--+--+--+--+--+--+--+--+--+--+
    0  1  2  3  4  5  6  7  8  9 
Path found! 16 steps:
(0, 0) -> (1, 1) -> (1, 2) -> (2, 3) -> (2, 4) ->
(2, 5) -> (2, 6) -> (2, 7) -> (2, 8) -> (3, 9) ->
(4, 9) -> (5, 9) -> (6, 9) -> (7, 9) -> (8, 9) ->
(9, 9)
```

## Modifying the Grid

To change the obstacles in the grid, modify the `findPath` method in `src/route_planner.cpp` where the grid is initialized (around line 70-80).

## License

This project is open source and available under the [MIT License](LICENSE).
