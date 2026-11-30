#include "GraphSearch.h"

#include <algorithm>
#include <queue>

namespace {

void depthFirstVisit(const Graph& graph, Vertex vertex, std::vector<bool>& visited,
                     std::vector<Vertex>& order) {
    visited[vertex] = true;
    order.push_back(vertex);
    for (const Vertex neighbor : graph[vertex]) {
        if (!visited[neighbor]) {
            depthFirstVisit(graph, neighbor, visited, order);
        }
    }
}

std::vector<Vertex> pathFromParents(Vertex start, Vertex goal,
                                    const std::vector<Vertex>& parent) {
    std::vector<Vertex> path;
    for (Vertex vertex = goal; vertex != start; vertex = parent[vertex]) {
        path.push_back(vertex);
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}

}  // namespace

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges) {
    Graph graph(vertexCount);
    for (const Edge& edge : edges) {
        const Vertex u = edge.first;
        const Vertex v = edge.second;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    for (std::vector<Vertex>& neighbors : graph) {
        std::sort(neighbors.begin(), neighbors.end());
        neighbors.erase(std::unique(neighbors.begin(), neighbors.end()), neighbors.end());
    }
    return graph;
}

std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal) {
    const std::size_t vertexCount = graph.size();
    std::vector<bool> visited(vertexCount, false);
    std::vector<Vertex> parent(vertexCount);
    std::queue<Vertex> queue;

    visited[start] = true;
    queue.push(start);

    while (!queue.empty()) {
        const Vertex current = queue.front();
        queue.pop();
        if (current == goal) {
            return pathFromParents(start, goal, parent);
        }
        for (const Vertex neighbor : graph[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                queue.push(neighbor);
            }
        }
    }
    return {};
}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start) {
    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> order;
    depthFirstVisit(graph, start, visited, order);
    return order;
}
