# Emergency Vehicle Route Finder

A console-based C program that models a city as an undirected graph. It
accepts location names and road connections, then finds routes from a starting
location to an emergency destination using **Breadth-First Search (BFS)** and
**Depth-First Search (DFS)**.

## Features

- Supports 1 to 10 locations
- Accepts custom names for every location
- Uses an adjacency matrix to store roads
- Undirected road connections
- BFS finds the shortest route in terms of number of stops
- DFS finds one available route
- Validates integer input and location/road numbers
- Handles cases where no route exists

## Technologies Used

- Language: C
- Graph representation: Adjacency matrix
- Route algorithms: Breadth-First Search and Depth-First Search
- Data structures: Queue, arrays, and recursive traversal

## Requirements

- A C compiler such as GCC or Clang
- macOS, Linux, or Windows with a C development environment

## Compile and Run

Open a terminal in the project folder and run:

```bash
gcc "Emergency Vehicle Route Finder.c" -o "Emergency Vehicle Route Finder"
./"Emergency Vehicle Route Finder"
```

With Clang:

```bash
clang "Emergency Vehicle Route Finder.c" -o "Emergency Vehicle Route Finder"
./"Emergency Vehicle Route Finder"
```

## Example

```text
Enter number of locations (1-10): 5

Enter location names:
Location 0: Hospital
Location 1: Main Road
Location 2: Fire Station
Location 3: Market
Location 4: Emergency Site

Enter number of roads: 5

Enter road connections using location numbers.
```

For example, connect locations with these source and destination pairs:

```text
0 1
1 2
1 3
3 4
2 4
```

Enter the starting location as `0` and the destination as `4`. The program
will display both the BFS shortest route and a DFS route.

## How It Works

1. The user enters the number of locations.
2. Each location is assigned an index from `0` to `n - 1`.
3. The user enters names for all locations.
4. Roads are added to the graph as bidirectional edges.
5. The starting location and emergency destination are selected.
6. BFS calculates the shortest route based on the fewest road stops.
7. DFS searches recursively and returns one available route.

## BFS and DFS Output

- **BFS**: Returns the shortest route and the total number of stops.
- **DFS**: Returns an available route found through recursive backtracking.
- If both locations are disconnected, the program prints that no route was found.

## Input Rules

- Location count must be between `1` and `10`.
- Road count cannot exceed the maximum possible road count.
- Source and destination indices must be valid and different.
- Location names can contain spaces, but they are limited to 49 characters.

## Complexity

For `V` locations and roads represented in an adjacency matrix:

| Operation | Time Complexity | Space Complexity |
|-----------|-----------------|------------------|
| Add road  | O(1)            | O(1)             |
| BFS       | O(V^2)          | O(V)             |
| DFS       | O(V^2)          | O(V)             |
