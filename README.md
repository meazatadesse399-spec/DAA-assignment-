# DAA Assignment: Network Design Using Kruskal's Algorithm

This project applies greedy algorithms to minimum spanning trees for designing a low-cost communication network.

## What the code does

Imagine a bunch of towns (vertices) and possible cables between them (edges), and each cable has a cost. We want to connect all the towns while spending as little as possible. Kruskal's algorithm solves this by:

1. Sorting the edges from cheapest to most expensive.
2. Adding the cheapest edge that does not create a cycle, using a disjoint-set data structure (DSU) to check connectivity.
3. Stopping when `V - 1` edges have been selected.
4. Adding the selected edge weights to get the minimum network cost.

## Why it's called greedy

At each step, the algorithm chooses the cheapest edge that is safe to add. For minimum spanning trees, this local choice produces a globally minimum solution.

## Implementation

`kruskal.cpp` contains the `kruskalMST()` function and a standalone example. The `Edge` structure and DSU helpers are included so the file can be compiled and tested on its own.

## Efficiency

Sorting the edges takes `O(E log E)` time. DSU operations with path compression and union by rank take nearly constant amortized time, so sorting dominates the overall complexity.

## Example

The sample program uses a graph with 6 vertices and 9 edges. It prints the selected minimum spanning tree and its total cost.
