# Pathfinding Visualizer

A C++ project focused on implementing, visualizing, and comparing classic pathfinding algorithms. The project explores unweighted and weighted search strategies across an interactive 20×20 grid containing obstacles and variable-cost terrains using **SFML 3.1.0**.

## Implemented Algorithms

| Algorithm | Strategy | Weighted | Optimal | Status |
|---|---|---|---|---|
| **BFS** (Breadth-First Search) | Level-by-level exploration using a queue (`std::queue`) | No | Yes (unweighted) | Completed |
| **DFS** (Depth-First Search) | Deep branch exploration using a stack (`std::stack`) | No | No | Completed |
| **Dijkstra** | Uniform-cost search using a min-heap (`std::priority_queue`) | Yes | Yes | Completed |
| **A\*** (A-Star) | Cost + Manhattan distance heuristic ($f = g + h$) | Yes | Yes | Completed |

## Technologies

- **C++17** — Core algorithm logic, STL data structures, and `std::chrono` benchmarking.
- **SFML 3.1.0** — Real-time 2D grid rendering, UI buttons, and keyboard/mouse input handling.
- **CMake** — Cross-platform build configuration and target management.

## Project Structure

```text
pathfinding-visualizer/
│
├── assets/
│   └── Roboto.ttf          # UI and metrics panel font
├── src/
│   ├── bfs.cpp             # Standalone console BFS implementation
│   ├── dfs.cpp             # Standalone console DFS implementation
│   ├── dijkstra.cpp        # Standalone console Dijkstra implementation
│   ├── astar.cpp           # Standalone console A* implementation
│   └── sfml_test.cpp       # Interactive SFML 3.1.0 visualizer
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Features

- Interactive Grid Editor: Click and drag to paint walls or weighted terrains, and dynamically reposition Start/End nodes.

- Weighted Terrain System: Four terrain types with distinct traversal costs (Normal = 1, Sand = 3, Water = 5, Mountain = 10) to evaluate cost-based pathfinding.

- Real-Time Search Animation: Step-by-step visualization of visited nodes and final path reconstruction via parent coordinate backtracking.

- Live Metrics Panel: Displays search status, total path cost, explored node count, and execution time in milliseconds (ms) for Dijkstra and A*.

- Standalone Console Targets: Independent CLI implementations for studying each algorithm in isolation.

## Controls & Interaction
### Algorithm Selection

Click any of the buttons in the top-left corner (BFS, DFS, DIJKSTRA, A*) to switch algorithms. Switching automatically cancels and clears any active search.

### Edit Modes & Actions
|Key |Mode / Action | Description|
|----|--------------|------------|
|1| Wall Mode|Place or remove impassable obstacles (supports click-and-drag).|
|2|Start Mode|Place or move the start node (Green).|
|3|End Mode|Place or move the target node (Red).|
|4|Terrain Mode|Paint weighted terrain cells (supports click-and-drag).|
|Space|Run|Start the selected pathfinding algorithm.|
|C|Clear|Cancel any active search and reset the entire grid.|

### Terrain Types (While in Terrain Mode)
|Key| Terrain| Traversal Cost| Grid Color|
|---|----------|------------------|-----------|
|N|	Normal|	1| Gray|
|A|	Arena (Sand)| 3| Beige|
|W|	Agua (Water)| 5| Cyan|
|M|	Montaña (Mountain)|	10|	Brown|

## Build and Run

### Requirements

- C++ compiler compatible with the project.
- CMake.
- SFML 3.1.0 for the graphics test and future visualization.

### Build

Clone the repository:

```bash
git clone https://github.com/Alex040901/pathfinding-visualizer.git
cd pathfinding-visualizer
```

Configure the project:

```bash
cmake -S . -B out/build
```

Build an individual algorithm:

```bash
cmake --build out/build --target bfs
```

Replace sfml_test with bfs, dfs, dijkstra, or astar to build the standalone console executables.

Note: Ensure the assets/Roboto.ttf directory is accessible from the working directory where the SFML executable runs so UI text and statistics render properly.

## Project Roadmap

- [x] Standalone console implementations (BFS, DFS, Dijkstra, A*).

- [x] Interactive grid visualization using SFML 3.1.0.

- [x] Animated visualization of explored nodes and path reconstruction.

- [x] Interactive obstacle and weighted terrain placement.

- [x] Mouse-based origin and destination selection.

- [x] On-screen algorithm selection interface and metrics panel.

- [ ] **Architecture Refactor:** Decouple grid data, rendering, and search algorithms into modular OOP classes (`Grid`, `Renderer`, `Pathfinder`).

- [ ] **State Separation:** Separate logical terrain layers from visual search states to preserve terrain rendering beneath visited/path nodes.

- [ ] Extend execution metrics (nodes explored and runtime) to BFS and DFS.

- [ ] Add diagonal movement toggle and Euclidean/Chebyshev heuristic options.

## Author

**Alejandro Castro**

Computer Engineering graduate interested in algorithms, robotics, artificial intelligence and software development.

---

This project was developed to explore pathfinding algorithms, data structures, and real-time graphical visualization in C++.