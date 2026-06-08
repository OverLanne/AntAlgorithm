# AntAlgorithm

Ant Colony Optimization (ACO) with dual pheromone system (positive + negative) for shortest path finding on a grid graph.

## How it works

- Cities are placed on a grid (3x3 to 5x5) with connections to orthogonal neighbors.
- A colony of M=25 ants searches for the shortest path from a start city to a finish city.
- Positive pheromone is deposited on edges used by successful ants, attracting future ants.
- Negative pheromone is placed on edges connected to user-specified counteraction cities, reducing their selection probability.
- Both pheromone types evaporate over time (RHO=0.5).
- The best path found is printed at the end.

## Features

- Grid-based graph with configurable width (3-5), height (3-5), and step (edge weight).
- Manhattan distance used as heuristic (closeness = Q / distance).
- Probabilistic transition rule: effective pheromone = max(0, positive - negative).
- 25 independent ants per iteration (each with its own path state).
- RAII-based memory management (no leaks).
- Console and file output (Proj.txt).

## Build

Requires C++17 compiler. No external dependencies.

```
mkdir build && cd build
cmake ..
cmake --build .
./AntAlgorithm.exe
```

Or directly with g++:

```
g++ -std=c++17 -I include src/*.cpp -o AntAlgorithm.exe
```

## Input

The program prompts for:

1. Grid width (3-5) and height (3-5)
2. Grid step (edge weight, integer >= 1)
3. Start city number (1-based)
4. Finish city number (1-based, different from start)
5. Number of counteraction cities
6. City numbers for each counteraction city (excludes start and finish)

## Output

- Console output: grid map, iteration progress, current paths with distances, final result with path visualization.
- File output: written to Proj.txt in the same directory, contains all console output.

## Example

```
Default Parameters:
Total Ants (M)                  25
Alpha (pheromone weight)        1
Beta (heuristic weight)         4
Colony Lifetime (T_MAX)         20
Evaporation Rate (RHO)          0.5
Negative Pheromone (VNP)        0.1

Enter Grid Width [3, 5] : 5
Enter Grid Height [3, 5] : 5
Enter Grid Step : 2
Enter start city from 1 to 25 : 4
Enter finish city from 1 to 25, excluding 4 : 24
Enter number of counteraction cities from 1 to 9 : 2
Enter NUMBERS of < 2 > counteraction cities, excluding START and FINISH city :
 #1  = 16
 #2  = 18

RESULT
Path length: 24
Path: |4| -> |3| -> |8| -> |7| -> |12| -> |13| -> |14| -> |9| -> |10| -> |15| -> |20| -> |19| -> |24|
```

## Parameters (Config.h)

| Parameter | Default | Description |
|-----------|---------|-------------|
| MATR_SIZE | 25      | Max cities (5x5) |
| ALPHA     | 1.0     | Pheromone importance |
| BETTA     | 4.0     | Heuristic importance |
| T_MAX     | 20      | Iterations count |
| Q         | 1.0     | Constant for closeness |
| RHO       | 0.5     | Evaporation coefficient |
| VNP       | 0.1     | Negative pheromone value |
| M         | 25      | Ants per iteration |
