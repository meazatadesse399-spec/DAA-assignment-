# Disjoint Set Union (DSU)

A Disjoint Set Union (DSU), also known as a Union-Find data structure, keeps track of elements partitioned into disjoint subsets.

It is used for connectivity problems in graphs, such as determining whether two vertices belong to the same connected component and detecting cycles in Kruskal's minimum spanning tree algorithm.

The DSU provides two primary operations:

1. `find()`: Determines which subset an element belongs to and returns its representative (root).
2. `unite()` (or union): Merges two different subsets into one.
