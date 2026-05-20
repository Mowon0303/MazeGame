# MazeGame

A C++ terminal maze game with random maze generation, multiple levels, and
template practice.

Template examples in `main.cpp`:

- `Position<T>` practices a type template.
- `MazeGame<Rows, Cols, TotalLevels>` practices non-type template parameters.
- `runGame<Game>()` practices a function template.

Current game setup:

- 3 random levels
- 11 rows by 21 columns
- Total step counter across all levels
- Random maze generation with a depth-first search backtracking algorithm

Build with:

```bash
g++ -std=c++17 -O2 -Wall -o MazeGame main.cpp
```

Run with:

```bash
./MazeGame
```

Controls:

- `W`: move up
- `A`: move left
- `S`: move down
- `D`: move right
- `Q`: quit
