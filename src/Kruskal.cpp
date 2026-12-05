#include "Kruskal.h"
#include "DSU.h"
#include <algorithm>

namespace {

long long runKruskalCore(int V,
                         const std::vector<Edge>& edges,
                         std::vector<Edge>& mstEdges,
                         std::vector<Edge>* sortedEdgesOut,
                         std::vector<KruskalStep>* traceOut) {
    mstEdges.clear();
    if (sortedEdgesOut) sortedEdgesOut->clear();
    if (traceOut) traceOut->clear();

    if (V <= 0) return 0;
    if (V == 1) return 0; // Single vertex requires 0 edges

    // Step 1: Sort a copy of edges in ascending order of weight
    std::vector<Edge> sortedEdges = edges;
    std::sort(sortedEdges.begin(), sortedEdges.end());
    if (sortedEdgesOut) {
        *sortedEdgesOut = sortedEdges;
    }

    DisjointSet dsu(V);
    long long totalCost = 0;
    int edgesCount = 0;
    int stepNumber = 0;

    // Step 2 & 3: Greedily pick cheapest edges that do not form a cycle
    for (const Edge& edge : sortedEdges) {
        if (edgesCount == V - 1) {
            break;
        }

        // Validate endpoints
        if (edge.source < 0 || edge.source >= V ||
            edge.destination < 0 || edge.destination >= V) {
            continue;
        }

        stepNumber++;
        int rootU = dsu.find(edge.source);
        int rootV = dsu.find(edge.destination);
        bool accepted = dsu.unite(edge.source, edge.destination);

        if (accepted) {
            mstEdges.push_back(edge);
            totalCost += edge.weight;
            edgesCount++;
        }

        if (traceOut) {
            KruskalStep step;
            step.stepNumber = stepNumber;
            step.edge = edge;
            step.rootU = rootU;
            step.rootV = rootV;
            step.accepted = accepted;
            step.runningCost = totalCost;
            step.mstEdgesSoFar = edgesCount;
            step.parentsSnapshot = dsu.getParents();
            step.ranksSnapshot = dsu.getRanks();
            traceOut->push_back(step);
        }
    }

    // Step 4: Verify connectivity (MST must contain V - 1 edges)
    if (edgesCount != V - 1) {
        return -1; // Disconnected graph: no spanning tree exists
    }

    return totalCost;
}

} // namespace

long long kruskalMST(int V, const std::vector<Edge>& edges, std::vector<Edge>& mstEdges) {
    return runKruskalCore(V, edges, mstEdges, nullptr, nullptr);
}

long long kruskalMSTWithTrace(int V,
                              const std::vector<Edge>& edges,
                              std::vector<Edge>& mstEdges,
                              std::vector<Edge>& sortedEdgesOut,
                              std::vector<KruskalStep>& traceOut) {
    return runKruskalCore(V, edges, mstEdges, &sortedEdgesOut, &traceOut);
}
