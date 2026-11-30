#include "GraphSearch.h"

#include <iostream>
#include <string_view>

int failures = 0;

void check(std::string_view name, bool passed) {
    std::cout << (passed ? "PASS " : "FAIL ") << name << '\n';
    failures += !passed;
}

int main() {
    const Graph campus = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}});
    check("campus neighbors", campus == Graph{{1, 2}, {0, 3}, {0, 4}, {1, 4}, {2, 3, 5}, {4}});
    check("BFS A to F", shortestPathBFS(campus, 0, 5) == std::vector<Vertex>{0, 2, 4, 5});
    check("DFS from A", depthFirstOrder(campus, 0) == std::vector<Vertex>{0, 1, 3, 4, 2, 5});

    const Graph noCE = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {3, 4}, {4, 5}});
    check("BFS without C-E", shortestPathBFS(noCE, 0, 5) == std::vector<Vertex>{0, 1, 3, 4, 5});
    check("DFS without C-E", depthFirstOrder(noCE, 0) == std::vector<Vertex>{0, 1, 3, 4, 5, 2});

    const Graph noEF = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}});
    check("BFS without E-F", shortestPathBFS(noEF, 0, 5).empty());
    check("DFS without E-F", depthFirstOrder(noEF, 0) == std::vector<Vertex>{0, 1, 3, 4, 2});

    check("BFS A to A", shortestPathBFS(campus, 0, 0) == std::vector<Vertex>{0});

    // own case: same campus, start at F instead of A
    check("BFS F to A", shortestPathBFS(campus, 5, 0) == std::vector<Vertex>{5, 4, 2, 0});

    return failures == 0 ? 0 : 1;
}
