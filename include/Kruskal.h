#ifndef KRUSKAL_H
#define KRUSKAL_H

#include <vector>
#include "Edge.h"

// ============================================================
// Student 3: Kruskal's Algorithm (Greedy MST)
// Sorts edges by weight, selects non-cycle edges using DSU,
// stops at V - 1 edges, and computes minimum total cost.
// ============================================================

// Snapshot of a single greedy edge-inspection step for visualization
struct KruskalStep {
    int stepNumber;
    Edge edge;
    int rootU;
    int rootV;
    bool accepted;
    long long runningCost;
    int mstEdgesSoFar;
    std::vector<int> parentsSnapshot;
    std::vector<int> ranksSnapshot;
};

/**
 * Runs Kruskal's algorithm on a graph with V vertices.
 * @param V Number of vertices (0 to V-1)
 * @param edges Input edge list
 * @param mstEdges Output parameter to receive edges chosen in the MST
 * @return Total minimum cost, or -1 if graph is disconnected
 */
long long kruskalMST(int V, const std::vector<Edge>& edges, std::vector<Edge>& mstEdges);

/**
 * Runs Kruskal's algorithm while recording sorted edges and a step-by-step DSU trace.
 * @param V Number of vertices (0 to V-1)
 * @param edges Input edge list
 * @param mstEdges Output parameter to receive edges chosen in the MST
 * @param sortedEdgesOut Output parameter receiving the sorted candidate edges
 * @param traceOut Output parameter receiving each step's DSU state and decision
 * @return Total minimum cost, or -1 if graph is disconnected
 */
long long kruskalMSTWithTrace(int V,
                              const std::vector<Edge>& edges,
                              std::vector<Edge>& mstEdges,
                              std::vector<Edge>& sortedEdgesOut,
                              std::vector<KruskalStep>& traceOut);

#endif // KRUSKAL_H
