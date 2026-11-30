# Tree and Graph Algorithm Visualizer (C++)

A beginner-friendly console program that **shows how tree and graph algorithms work, step by step**. Trees and graphs are drawn as text pictures and redrawn as each algorithm runs.

![Binary search tree](docs/images/01-tree.png)

## Features

**Binary Search Tree**
- Draw the tree with the root on top
- Preorder, Inorder and Postorder traversal (DFS)
- Level-order traversal (BFS)
- Search with every comparison shown
- Insert values and find the height

**Weighted, Undirected Graph**
- Graph drawing and adjacency list
- Breadth First Search (BFS) with the queue at each step
- Depth First Search (DFS) with the stack and backtracking
- Kruskal's Minimum Spanning Tree

**General**
- Use the built-in sample or enter your own data
- Step-by-step mode or show everything at once
- Input validation
- Uses only the standard C++ library

## Getting Started

### Requirements
A C++ compiler that supports C++11, such as `g++`.

### Download
```bash
git clone https://github.com/YOUR-USERNAME/tree-graph-visualizer.git
cd tree-graph-visualizer
```

### Compile and Run

Linux or macOS:
```bash
g++ -std=c++11 tree_graph_algorithms.cpp -o algo
./algo
```

Windows (MinGW):
```bash
g++ -std=c++11 tree_graph_algorithms.cpp -o algo.exe
.\algo.exe
```

## Visual Guide

> Tip: maximize the terminal window so the drawings do not wrap.

### How the menus connect

```
Start
 |
 +-- Step mode?  1 = wait for Enter, 0 = show all at once
 |
 +-- Main menu
      |
      +-- 1. Tree algorithms ---> sample tree or your own values
      |        1 Draw      2 Preorder   3 Inorder     4 Postorder
      |        5 Level order   6 Search   7 Height    8 Insert
      |        0 Back
      |
      +-- 2. Graph algorithms --> sample graph or your own graph
      |        1 Show      2 BFS        3 DFS         4 Kruskal
      |        0 Back
      |
      +-- 0. Exit
```

### What the symbols mean

| Symbol | Meaning |
|--------|---------|
| `[x]` | Current node |
| `*x*` | Already visited |
| `(x)` | Not visited yet |
| `###` | Edge chosen by BFS, DFS or Kruskal |
| `???` | Edge Kruskal is checking |

### Step 1: Start the program
Choose the step mode, then choose trees or graphs.

![Start screen](docs/images/00-start.png)

### Step 2: Search in a tree
Type `1` (trees), `1` (sample tree), `6` (search), then `60`.

![Tree search](docs/images/02-search.png)

### Step 3: View the sample graph
From the main menu, type `2` (graphs), then `1` (sample graph).

![Sample graph](docs/images/03-graph.png)

### Step 4: Run BFS
Type `2`, then start vertex `1`. BFS uses a **queue** and visits nearby vertices first.

![BFS step](docs/images/04-bfs.png)

### Step 5: Run DFS
Type `3`, then start vertex `1`. DFS uses a **stack** and goes deep before backtracking.

![DFS step](docs/images/05-dfs.png)

### Step 6: Run Kruskal's algorithm
Type `4`. Edges are checked from the smallest weight, and any edge that makes a cycle is rejected.

![Kruskal result](docs/images/06-kruskal.png)

## Entering Your Own Data

**Tree:** enter how many values (1 to 30), then each value (-9999 to 9999). Press Enter after each one. Repeated values are skipped.

**Graph:** enter the number of vertices (2 to 20), the number of edges, then each edge as *from*, *to* and *weight*. Press Enter after each one.

## Expected Output for the Samples

| Algorithm | Result |
|-----------|--------|
| Preorder | 50 30 20 40 70 60 80 |
| Inorder | 20 30 40 50 60 70 80 |
| Postorder | 20 40 30 60 80 70 50 |
| Level order | 50 30 70 20 40 60 80 |
| BFS from 1 | 1 2 3 4 5 6 |
| DFS from 1 | 1 2 3 5 4 6 |
| Kruskal | Total weight 17 |

## Time Complexity

`V` = vertices, `E` = edges, `h` = tree height, `n` = tree nodes.

| Operation | This program |
|-----------|--------------|
| Tree search and insert | O(h) |
| Tree traversal (algorithm only) | O(n) |
| BFS and DFS (adjacency matrix) | O(V²) |
| Kruskal (matrix, simple union-find) | O(V² + E log E + EV) |

These figures describe the algorithms and do not include the time spent drawing.

## Limitations

- Drawings of custom graphs can overlap when there are many vertices or edges. About 6 or fewer looks best.
- Large trees may be wider than the terminal.
- The graph is undirected and uses positive weights.

## Project Structure

```
tree-graph-visualizer/
├── tree_graph_algorithms.cpp
├── README.md
├── LICENSE
├── .gitignore
└── docs/
    └── images/
```

## Author

**Kazi Morsaline Ahasan**

## License

This project is licensed under the [MIT License](LICENSE).
