# CCDSALG S40B MCO2 - Group 5

## 1. Overview

The GitHub repository for S40B Group 5's Machine Problem 2 (MCO2) in Data Structures and Algorithms (CCDSALG).

## 2. Group Members

**Section:** S40B

- Dwayne Cipriano
- Elijah Rexson Mayor
- Mark Stephen Nucum

## 3. Project Description

This project implements a Slay the Spire map generator, traversal system, and graph representation using the C programming language. It uses an 8-column by 12-row grid with randomized node placement, non-crossing forward edges, and weighted event probabilities.

The project represents the generated map through a Node Position & Type Table, Adjacency Matrix, and Adjacency List. It also utilizes Breadth-First Search (BFS) and Depth-First Search (DFS) algorithms to evaluate four traversal objectives: most treasure nodes, most mystery nodes, safest route, and most dangerous route. Finally, it compares the execution runtimes of both algorithms.

## 4. Expected Output

### 4.1 Map Generation & Node Position/Type Table

- Displays active nodes with their Node ID, Row, Column, and Node Type (Enemy, Mystery, Treasure, Rest, or Merchant).
- Implements 3–5 Enemy nodes on the first row and 3–5 Rest nodes on the last row.
- Applies weighted node probabilities:
  - Enemy: 40%
  - Mystery: 25%
  - Treasure: 15%
  - Rest: 15%
  - Merchant: 5%
- Prevents consecutive Rest, Treasure, and Merchant nodes of the same type.
- Generates non-crossing forward edges.

### 4.2 Graph Representations

**Adjacency Matrix**
- Displays a matrix where 1 represents a directed edge from a source node to a destination node, while 0 represents no direct edge.

**Adjacency List**
- Displays each active node with its outgoing destination node IDs.
- Includes memory deallocation after displaying the adjacency list.

### 4.3 DFS & BFS Traversal Results

Displays the resulting paths and node counts for the following objectives:

- Most Treasure Nodes
- Most Mystery Nodes
- Safest Route (fewest Enemy nodes)
- Most Dangerous Route (most Enemy nodes)

### 4.4 Comparative Runtime Summary

Displays side-by-side execution runtimes comparing BFS and DFS across the four traversal objectives.

## 5. Comparative Runtime Analysis

The execution runtimes of Breadth-First Search (BFS) and Depth-First Search (DFS) were compared across six generated maps. Each algorithm was evaluated using four traversal objectives: Most Treasure Nodes, Most Mystery Nodes, Safest Route, and Most Dangerous Route.

### Average Runtime Results

| Traversal Objective | Average BFS (ms) | Average DFS (ms) |
|---|---:|---:|
| Most Treasure | 0.003694 | 0.002260 |
| Most Mystery | 0.003743 | 0.002306 |
| Safest Route | 0.003858 | 0.002300 |
| Most Dangerous | 0.003687 | 0.002255 |
| **Overall Average** | **0.003746** | **0.002280** |

The recorded results show that DFS consistently achieved lower average execution times than BFS across all 24 comparisons. The overall average runtime of BFS was approximately **0.003746 milliseconds**, while DFS recorded approximately **0.002280 milliseconds**. Based on these measurements, DFS was approximately **39.12% faster** than BFS in the conducted tests.

These findings represent the observed performance of both algorithms on the six tested maps. Actual execution times may vary depending on the generated map and system conditions.

## 6. Program Instructions

### Requirements

- GCC compiler installed on your computer.
- All project source files located in the same directory:
  - `phase2.c`
  - `phase3.c`
  - `phase3.h`

### How to Compile and Run

1. Open Command Prompt or a terminal.
2. Navigate to the project directory containing the source files.
3. Compile the program using GCC:

   ```bash
   gcc -std=c99 -Wall -Wextra -pedantic phase2.c phase3.c -o mco2.exe
   ```

4. Run the compiled program:

   ```bash
   mco2.exe
   ```

### Expected Program Output

When successfully executed, the program displays:

- Generated Slay the Spire map and Node Position & Type Table.
- Adjacency Matrix.
- Adjacency List.
- BFS and DFS traversal results for all four objectives.
- Execution runtimes comparing BFS and DFS.

The program generates a random map each time it is executed, so node placements, traversal paths, and execution times may vary.

## 7. Member Contribution Declaration

| Group Member | Assigned Phase | Contribution |
|---|---|---|
| Dwayne Cipriano | Phase 1 – Map Generation Algorithm | Developed the map generation algorithm, including node placement and map generation rules. |
| Elijah Rexson Mayor | Phase 2 – Graph Representation | Developed the graph representation, including the Adjacency Matrix and Adjacency List. |
| Mark Stephen Nucum | Phase 3 – Traversal Algorithm | Developed the BFS and DFS traversal algorithms for the four required path objectives. |
| All Members | Phase 4 – Results and Documentation | Contributed to testing, results analysis, documentation, and final project preparation. |
