# Network Design Using Greedy Algorithms for Minimum Spanning Trees

A collaborative university project for **Design and Analysis of Algorithms (DAA)** implementing an optimal communication network layout using Kruskal's Minimum Spanning Tree (MST) algorithm in C++17, complete with automated verification and multi-mode visualization.

---

## 1. Project Title & Overview
**Project Title**: Network Design Using Greedy Algorithms for Minimum Spanning Trees
**Course**: Design and Analysis of Algorithms (DAA)
**Algorithm**: Kruskal's Algorithm with Disjoint Set Union (DSU)
**Language**: C++17 (plus HTML5/SVG Interactive Visualizer)
**Lead Branch**: `Branch-5/testing-documentation`

In communication and telecommunication network design, stations, computers, or regional hubs must be interconnected with cables, optical fibers, or microwave links. Each link carries an associated capital expenditure (cost, distance, or latency). The objective is to interconnect all $V$ hubs into a unified connected network at the **minimum total cost** without creating circular dependencies (redundant cycles).

---

## 2. Problem Statement & Objectives
- **Problem Statement**: Given a connected, undirected, weighted graph $G = (V, E)$ where vertices represent network nodes and edges represent candidate communication links with non-negative weights $w(u, v)$, determine a subgraph $T \subseteq E$ connecting all vertices such that the total weight $\sum_{e \in T} w(e)$ is minimized and $T$ contains no cycles.
- **Objectives**:
  1. Build an efficient C++ application modeling communication networks.
  2. Implement Kruskal's greedy strategy combined with an optimized Disjoint Set Union (DSU) data structure.
  3. Validate input integrity (reject negative vertices, negative edge weights, invalid IDs, and non-numeric characters).
  4. Detect disconnected networks and avoid false spanning trees.
  5. Visualize how Kruskal's algorithm and DSU work step-by-step (in the CLI, browser, and documentation).
  6. Conduct automated unit and boundary tests covering all edge cases.

---

## 3. Group Member Responsibilities & Attribution

| Student | Assigned Component | Contributions & Implementation Files | Original Branch |
| :--- | :--- | :--- | :--- |
| **Student 1** | **Edge Structure** | Defined weighted edge representation and sorting comparator (`include/Edge.h`, `edge.cpp`). | `origin/Branch-1/edge` |
| **Student 2** | **Disjoint Set Union (DSU)** | Implemented cycle detection using path compression, union by rank, and state inspection (`include/DSU.h`, `src/DSU.cpp`, `dsu.cpp`). | `origin/Branch-2/dsu` |
| **Student 3** | **Kruskal's Algorithm** | Implemented the greedy MST edge-selection engine, step-trace recorder, overflow-safe accumulation, and connectivity checking (`include/Kruskal.h`, `src/Kruskal.cpp`, `kruskal.cpp`). | `origin/Branch-3/kruskal` |
| **Student 4** | **Input & Validation** | Built robust console/stream reading with bounds validation, error handling, and 1-based to 0-based coordinate normalization (`include/InputHandler.h`, `src/InputHandler.cpp`, `branch.cpp`). | `origin/Branch-4` |
| **Student 5** | **Integration, Testing, Visualization & Docs** | Project integration lead: resolved merge conflicts, built modular architecture, implemented 13-point automated test suite, added CLI trace mode + interactive HTML visualizer + Mermaid diagrams, wrote build automation, and authored complete documentation (`src/main.cpp`, `tests/test_suite.cpp`, `visualizer/index.html`, `README.md`, `compile.bat`, `run_tests.bat`). | `Branch-5/testing-documentation` |

---

## 4. System Architecture & Algorithm Visualization

### A. Modular System Architecture

```mermaid
flowchart LR
    S1["Student 1: Edge.h<br/>Weighted Edge & Comparator"] --> S3["Student 3: Kruskal.h / Kruskal.cpp<br/>Greedy MST & Step Trace"]
    S2["Student 2: DSU.h / DSU.cpp<br/>Path Compression & Union by Rank"] --> S3
    S4["Student 4: InputHandler.h / .cpp<br/>Validation & 1->0 Normalization"] --> S5["Student 5: main.cpp<br/>CLI Driver & Trace Printer"]
    S3 --> S5
    S3 --> T["Student 5: tests/test_suite.cpp<br/>13 Automated Unit Tests"]
    S4 --> T
    V["Student 5: visualizer/index.html<br/>Interactive Browser Visualizer"] -. Mirrors Logic .-> S3
```

### B. Kruskal's Algorithm Execution Flowchart

```mermaid
flowchart TD
    A["Start: Read V vertices & E edges"] --> B["Sort edges by ascending weight: O(E log E)"]
    B --> C["Initialize DSU: parent[i]=i, rank[i]=0"]
    C --> D{"More edges AND<br/>mstEdges < V - 1?"}
    D -- "No" --> E{"mstEdges == V - 1?"}
    E -- "Yes" --> F["Return Total MST Cost & Edges"]
    E -- "No" --> G["Return -1: Graph Disconnected"]
    D -- "Yes" --> H["Take next cheapest edge (u, v, w)"]
    H --> I{"find(u) == find(v)?"}
    I -- "Yes (Cycle)" --> J["Reject Edge (Skip)"] --> D
    I -- "No (Safe)" --> K["unite(u, v), Add Edge to MST,<br/>totalCost += w, mstEdges++"] --> D
```

### C. Sample 6-Vertex Network: Input Graph vs. Minimum Spanning Tree

The 6-vertex, 9-edge sample network contains redundant links (cycles). Kruskal's algorithm selects the **5 cheapest acyclic edges** for a total cost of **12**:

```mermaid
flowchart LR
    subgraph Input["Candidate Network (9 Edges)"]
        1 ---|"4"| 2
        1 ---|"4"| 3
        2 ---|"2"| 3
        2 ---|"1"| 4
        3 ---|"3"| 4
        3 ---|"2"| 6
        3 ---|"4"| 5
        4 ---|"3"| 5
        6 ---|"3"| 5
    end

    subgraph MST["Resulting MST (5 Edges, Cost = 12)"]
        M2((2)) ---|"1"| M4((4))
        M2 ---|"2"| M3((3))
        M3 ---|"2"| M6((6))
        M4 ---|"3"| M5((5))
        M1((1)) ---|"4"| M2
    end
```

---

## 5. Interactive & CLI Visualizations

This repository includes three complementary ways to visualize how the system works:

### 1. Interactive Browser Visualizer (`visualizer/index.html`)
Open `visualizer/index.html` directly in any web browser (no server or external dependencies required):
- **Step-by-Step Playback**: Use **Next Step**, **Prev Step**, **Auto Play**, and **Reset** to animate every edge check.
- **Live DSU Component Coloring**: Vertices sharing the same DSU root automatically share the same color as `unite()` merges components.
- **Sorted Edge Queue & Live `parent[]` / `rank[]` Table**: Inspect path compression, union by rank, accepted MST edges (green), and rejected cycle edges (red dashed).
- **Presets & Custom Input**: Includes presets for the 6-vertex network, cycle prevention, disconnected graph, and equal-weight graph, plus drag-and-drop vertex positioning.

### 2. C++ Console Step-by-Step Trace Mode (`--trace`)
Run the compiled C++ application with `--trace` (or answer `y` when prompted interactively):
```bash
./network_mst.exe --trace
```
Prints the sorted edge queue, each `find(u)` / `find(v)` comparison, `ACCEPTED` vs `REJECTED (cycle detected!)` decisions, live `parent[]` and `rank[]` snapshots, and running cost.

### 3. GitHub Mermaid Diagrams
Rendered directly in Section 4 above on GitHub.

---

## 6. Algorithm Explanation & Greedy Strategy

Kruskal's algorithm relies on the **Greedy Choice Property** and **Optimal Substructure**:

1. **Greedy Choice Property**: A globally optimal spanning tree can be reached by continually selecting the locally optimal (cheapest) edge that does not violate the acyclic property.
2. **Algorithm Execution Flow**:
   - **Step 1 (Sort)**: Sort all edges in non-decreasing order of their weights: $w(e_1) \le w(e_2) \le \dots \le w(e_m)$.
   - **Step 2 (Initialize Sets)**: Place every vertex $v \in V$ into its own disjoint singleton set.
   - **Step 3 (Greedy Selection & Cycle Check)**: Iterate through sorted edges. For each edge $(u, v)$:
     - Query `DSU.find(u)` and `DSU.find(v)`.
     - If both roots are equal, adding $(u, v)$ creates a cycle $\rightarrow$ **discard edge**.
     - If roots differ, the edge bridges two separate components $\rightarrow$ **include edge in MST**, add weight to total cost, and call `DSU.unite(u, v)`.
   - **Step 4 (Termination)**: Terminate early as soon as $V - 1$ edges are selected.
   - **Step 5 (Connectivity Verification)**: If the loop finishes with fewer than $V - 1$ edges, the graph is disconnected; report that no spanning tree exists.

---

## 7. Data Structures & Efficiency Analysis

### Data Structures Used
- **`std::vector<Edge>`**: Efficient, contiguous storage for edge lists, permitting cache-friendly sorting via `std::sort`.
- **Disjoint Set Union (DSU)**:
  - **Path Compression**: During `find(x)`, recursively points every node directly to the root, reducing subsequent lookup costs.
  - **Union by Rank**: During `unite(u, v)`, attaches the shallower tree under the root of the deeper tree, keeping tree height bounded by $O(\log V)$.

### Asymptotic Complexity
- **Time Complexity**:
  - Edge Sorting: $O(E \log E)$. Since $E \le V^2$, $\log E \le 2 \log V$, which is $O(E \log V)$.
  - DSU Operations: $2E$ finds and at most $V - 1$ unions take $O(E \cdot \alpha(V))$, where $\alpha$ is the Inverse Ackermann function ($\alpha(V) < 5$ for all practical input sizes).
  - **Total Time Complexity**: $\mathbf{O(E \log E)}$ or $\mathbf{O(E \log V)}$.
- **Space Complexity**:
  - Edge storage: $O(E)$.
  - DSU structures (`parent` and `rank` vectors): $O(V)$.
  - **Total Auxiliary Space**: $\mathbf{O(V + E)}$.

---

## 8. Project Architecture

```text
DAA-assignment-/
|-- include/
|   |-- Edge.h             # Student 1: Edge definition & comparator
|   |-- DSU.h              # Student 2: Disjoint Set Union class declaration
|   |-- Kruskal.h          # Student 3: Kruskal MST & trace interfaces
|   `-- InputHandler.h     # Student 4: User/stream input handling & validation
|-- src/
|   |-- DSU.cpp            # Student 2: DSU path compression & union by rank
|   |-- Kruskal.cpp        # Student 3: Kruskal algorithm engine & step recorder
|   |-- InputHandler.cpp   # Student 4: Stream/console input parser & index normalizer
|   `-- main.cpp           # Student 5: Main integrated driver & CLI trace mode
|-- tests/
|   `-- test_suite.cpp     # Student 5: Formal 13-case automated test suite
|-- visualizer/
|   `-- index.html         # Student 5: Interactive browser MST & DSU visualizer
|-- .gitignore             # Student 5: Excludes binaries and IDE build artifacts
|-- compile.bat            # Student 5: Windows build script (C++17)
|-- run_tests.bat          # Student 5: Windows automated test runner
`-- README.md              # Student 5: Comprehensive documentation & diagrams
```

---

## 9. Compilation & Execution Guide

### Requirements
- Any C++17 compliant compiler (`g++` / MinGW-w64, Clang, or MSVC).

### Manual Compilation
```bash
# Compile integrated main program
g++ -std=c++17 -Wall -Wextra -Iinclude src/DSU.cpp src/Kruskal.cpp src/InputHandler.cpp src/main.cpp -o network_mst.exe

# Compile automated test suite
g++ -std=c++17 -Wall -Wextra -Iinclude src/DSU.cpp src/Kruskal.cpp src/InputHandler.cpp tests/test_suite.cpp -o test_suite.exe
```

### Windows Batch Scripts & Visualization
- Compile the application: `compile.bat`
- Run with interactive trace mode: `network_mst.exe --trace`
- Compile and run all automated tests: `run_tests.bat`
- Launch interactive web visualizer: open `visualizer/index.html` in any browser

---

## 10. Sample Input and Execution

### Input
```text
6
9
1 2 4
1 3 4
2 3 2
3 4 3
3 6 2
3 5 4
4 5 3
6 5 3
2 4 1
```

### Output (with `--trace`)
```text
===============================================================
   STEP-BY-STEP KRUSKAL & DSU TRACE VISUALIZATION
===============================================================
Sorted Candidate Edges (ascending weight):
  (2--4, w=1), (2--3, w=2), (3--6, w=2), (3--4, w=3), (4--5, w=3), (6--5, w=3), (1--2, w=4), (1--3, w=4), (3--5, w=4)
---------------------------------------------------------------
Step 1: Inspect Edge (2 -- 4, cost=1)
    DSU find(2)=2, find(4)=4 -> ACCEPTED (unite components)
    parent: [1->1, 2->2, 3->3, 4->2, 5->5, 6->6]
    rank  : [1->0, 2->1, 3->0, 4->0, 5->0, 6->0]
    Progress: 1 / 5 edges | Running Cost = 1
...
Step 4: Inspect Edge (3 -- 4, cost=3)
    DSU find(3)=2, find(4)=2 -> REJECTED (cycle detected!)
    parent: [1->1, 2->2, 3->2, 4->2, 5->5, 6->2]
    rank  : [1->0, 2->1, 3->0, 4->0, 5->0, 6->0]
    Progress: 3 / 5 edges | Running Cost = 5
...
Total Minimum Network Installation Cost: 12
Number of Network Links in MST: 5 (Expected V - 1 = 5)
```

---

## 11. Comprehensive Testing & Verification Results

All 13 automated test cases were executed against the compiled C++17 binary:

| Test ID | Test Category | Input Configuration | Expected Output | Actual Output | Result |
| :---: | :--- | :--- | :--- | :--- | :---: |
| **1** | Normal connected graph | $V=6, E=9$ with varied weights | Total Cost = 12, $V-1=5$ edges | Total Cost = 12, 5 edges | **PASS** |
| **2** | Disconnected graph | $V=4, E=2$ (1-2 and 3-4 isolated) | Returns -1 (No MST exists) | Returned -1 | **PASS** |
| **3** | Cycle prevention | Triangle $V=3, E=3$ weights 1, 2, 3 | Skips edge (1,3); Cost = 3 | Cost = 3, 2 edges chosen | **PASS** |
| **4** | Single vertex | $V=1, E=0$ | Cost = 0, 0 edges | Cost = 0, 0 edges | **PASS** |
| **5** | Invalid vertex numbers | $V=4$, edge references vertex 9 | Input rejected with bounds error | Rejected invalid index | **PASS** |
| **6** | Negative vertex count | $V=-5, E=2$ | Input rejected ($V \le 0$) | Rejected negative vertices | **PASS** |
| **7** | Negative edge count | $V=4, E=-3$ | Input rejected ($E < 0$) | Rejected negative edges | **PASS** |
| **8** | Non-numeric input | `four 3` | Stream fail-bit caught & rejected | Rejected non-numeric input | **PASS** |
| **9** | Missing input values | Declared 2 edges, only 1 supplied | Detects incomplete stream | Detected missing values | **PASS** |
| **10** | Negative edge weights | Edge with weight -5 | Input rejected (non-negative required) | Rejected negative weight | **PASS** |
| **11** | Multiple components | $V=5, E=3$, vertex 5 isolated | Returns -1 (Incomplete spanning tree) | Returned -1 | **PASS** |
| **12** | Equal edge weights | Square $V=4, E=4$, all weights 5 | Picks any 3 edges, Cost = 15 | Cost = 15, 3 edges chosen | **PASS** |
| **13** | Step-by-step trace & DSU snapshots | $V=6, E=9$ via `kruskalMSTWithTrace` | Sorted edges, Cost=12, 5 accepted, $\ge 1$ cycle rejected | Cost=12, Accepted=5, Rejected>=1 | **PASS** |
