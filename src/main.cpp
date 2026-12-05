#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include "Edge.h"
#include "DSU.h"
#include "Kruskal.h"
#include "InputHandler.h"

// ============================================================
// Student 5: Integration Driver & Testing Program
// Integrates modules from Students 1, 2, 3, 4, 5
// Supports optional step-by-step console trace (--trace or y/n)
// ============================================================

void printBanner() {
    std::cout << "===============================================================\n";
    std::cout << "   DESIGN AND ANALYSIS OF ALGORITHMS - PROJECT 1\n";
    std::cout << "   Network Design Using Greedy Algorithm (Kruskal's MST)\n";
    std::cout << "===============================================================\n";
    std::cout << " Contributors:\n";
    std::cout << "   Student 1: Edge Structure\n";
    std::cout << "   Student 2: Disjoint Set Union (DSU)\n";
    std::cout << "   Student 3: Kruskal's MST Algorithm\n";
    std::cout << "   Student 4: User Input & Graph Validation\n";
    std::cout << "   Student 5: Testing, Documentation, Integration Lead\n";
    std::cout << "===============================================================\n\n";
}

void printArrayOneBased(const std::string& label, const std::vector<int>& values, bool addOne) {
    std::cout << "    " << label << ": [";
    for (size_t i = 0; i < values.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << (i + 1) << "->" << (values[i] + (addOne ? 1 : 0));
    }
    std::cout << "]\n";
}

void printStepTrace(int vertices,
                    const std::vector<Edge>& sortedEdges,
                    const std::vector<KruskalStep>& trace) {
    std::cout << "\n===============================================================\n";
    std::cout << "   STEP-BY-STEP KRUSKAL & DSU TRACE VISUALIZATION\n";
    std::cout << "===============================================================\n";
    std::cout << "Sorted Candidate Edges (ascending weight):\n  ";
    for (size_t i = 0; i < sortedEdges.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << "(" << (sortedEdges[i].source + 1) << "--"
                  << (sortedEdges[i].destination + 1)
                  << ", w=" << sortedEdges[i].weight << ")";
    }
    std::cout << "\n---------------------------------------------------------------\n";

    for (const KruskalStep& step : trace) {
        int u = step.edge.source + 1;
        int v = step.edge.destination + 1;
        int rU = step.rootU + 1;
        int rV = step.rootV + 1;

        std::cout << "Step " << step.stepNumber << ": Inspect Edge ("
                  << u << " -- " << v << ", cost=" << step.edge.weight << ")\n";
        std::cout << "    DSU find(" << u << ")=" << rU
                  << ", find(" << v << ")=" << rV << " -> "
                  << (step.accepted ? "ACCEPTED (unite components)"
                                    : "REJECTED (cycle detected!)")
                  << "\n";
        printArrayOneBased("parent", step.parentsSnapshot, true);
        printArrayOneBased("rank  ", step.ranksSnapshot, false);
        std::cout << "    Progress: " << step.mstEdgesSoFar << " / "
                  << (vertices > 0 ? vertices - 1 : 0)
                  << " edges | Running Cost = " << step.runningCost << "\n";
    }
    std::cout << "===============================================================\n";
}

int main(int argc, char* argv[]) {
    bool forceTrace = false;
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--trace") {
            forceTrace = true;
        }
    }

    printBanner();

    GraphInput graph;
    if (!InputHandler::readFromConsole(graph)) {
        std::cerr << "\nTerminating due to input error.\n";
        return 1;
    }

    bool showTrace = forceTrace;
    if (!forceTrace) {
        std::cout << "\nShow step-by-step algorithm & DSU visualization? (y/n): ";
        char choice = 'n';
        if (std::cin >> choice && (choice == 'y' || choice == 'Y')) {
            showTrace = true;
        }
    }

    std::cout << "\n---------------------------------------------------------------\n";
    std::cout << "Executing Kruskal's Minimum Spanning Tree Algorithm...\n";
    std::cout << "---------------------------------------------------------------\n";

    std::vector<Edge> mstEdges;
    std::vector<Edge> sortedEdges;
    std::vector<KruskalStep> trace;
    long long totalCost = showTrace
        ? kruskalMSTWithTrace(graph.vertices, graph.edges, mstEdges, sortedEdges, trace)
        : kruskalMST(graph.vertices, graph.edges, mstEdges);

    if (showTrace) {
        printStepTrace(graph.vertices, sortedEdges, trace);
    }

    if (totalCost == -1) {
        std::cout << "\n[RESULT] Graph is DISCONNECTED!\n";
        std::cout << "No spanning tree exists because one or more communication nodes\n";
        std::cout << "cannot reach the rest of the network.\n";
        return 0;
    }

    std::cout << "\n[RESULT] Minimum Spanning Tree successfully generated:\n";
    std::cout << std::left << std::setw(12) << "Source"
              << std::setw(16) << "Destination"
              << "Cost (Weight)\n";
    std::cout << "---------------------------------------------------------------\n";

    for (const Edge& edge : mstEdges) {
        // Output back in 1-based indexing for user clarity
        int u = edge.source + 1;
        int v = edge.destination + 1;
        std::cout << std::left << std::setw(12) << u
                  << std::setw(16) << v
                  << edge.weight << "\n";
    }

    std::cout << "---------------------------------------------------------------\n";
    std::cout << "Total Minimum Network Installation Cost: " << totalCost << "\n";
    std::cout << "Number of Network Links in MST: " << mstEdges.size()
              << " (Expected V - 1 = " << (graph.vertices - 1) << ")\n";
    std::cout << "===============================================================\n";

    return 0;
}
