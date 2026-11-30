#include "GraphSearch.h"

#include <iostream>
#include <string>
#include <vector>

char letter(Vertex v) {
    return static_cast<char>('A' + v);
}

void printBFS(const std::vector<Vertex>& path) {
    if (path.empty()) {
        std::cout << "Empty path";
        return;
    }
    for (std::size_t i = 0; i < path.size(); ++i) {
        if (i != 0) {
            std::cout << " → ";
        }
        std::cout << letter(path[i]);
    }
    std::cout << " (" << (path.size() - 1) << " walkways)";
}

void printDFS(const std::vector<Vertex>& order) {
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (i != 0) {
            std::cout << ", ";
        }
        std::cout << letter(order[i]);
    }
}

void runCase(const std::string& label, const Graph& graph, Vertex start, Vertex goal) {
    std::cout << label << '\n';
    std::cout << "  BFS path: ";
    printBFS(shortestPathBFS(graph, start, goal));
    std::cout << '\n';
    std::cout << "  DFS order: ";
    printDFS(depthFirstOrder(graph, start));
    std::cout << "\n\n";
}

int main() {
    const std::vector<Edge> campusEdges = {
        {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}
    };
    const Graph campus = buildGraph(6, campusEdges);

    runCase("Original campus, A to F", campus, 0, 5);

    // C-E dropped, both directions gone because we never add the edge
    const Graph noCE = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {3, 4}, {4, 5}});
    runCase("Close C–E in both directions, A to F", noCE, 0, 5);

    const Graph noEF = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}});
    runCase("Close E–F in the original campus, A to F", noEF, 0, 5);

    runCase("Original campus, A to A", campus, 0, 0);

    return 0;
}
