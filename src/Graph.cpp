#include "Graph.hpp"
#include <algorithm>
#include <fstream>
#include <queue>
#include <stdexcept>

Graph::Graph(int num_nodes)
    : n(num_nodes), m(0), adj(num_nodes), rev_adj(num_nodes), undirected_adj(num_nodes) {}

void Graph::addEdge(int u, int v) {
    if (u < 0 || u >= n || v < 0 || v >= n) return;
    adj[u].push_back(v);
    rev_adj[v].push_back(u);
    undirected_adj[u].push_back(v);
    if (u != v) {
        undirected_adj[v].push_back(u);
    }
    m++;
}

Graph Graph::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("No se pudo abrir el archivo: " + filename);
    }
    int num_nodes = 0, num_edges = 0;
    in >> num_nodes >> num_edges;
    (void)num_edges; // El total real de aristas se cuenta en addEdge()
    Graph g(num_nodes);
    int u, v;
    while (in >> u >> v) {
        g.addEdge(u, v);
    }
    return g;
}

void Graph::dfsReach(int u, std::vector<bool>& visited) const {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfsReach(v, visited);
        }
    }
}

bool Graph::isReachableDFS(int src, int dst) const {
    if (src < 0 || src >= n || dst < 0 || dst >= n) return false;
    std::vector<bool> visited(n, false);
    dfsReach(src, visited);
    return visited[dst];
}

std::vector<int> Graph::reachableNodesDFS(int src) const {
    std::vector<int> result;
    if (src < 0 || src >= n) return result;
    std::vector<bool> visited(n, false);
    dfsReach(src, visited);
    for (int i = 0; i < n; ++i) {
        if (visited[i]) result.push_back(i);
    }
    return result;
}

std::vector<int> Graph::shortestPathBFS(int src, int dst) const {
    if (src < 0 || src >= n || dst < 0 || dst >= n) return {};
    std::vector<int> parent(n, -1);
    std::vector<bool> visited(n, false);
    std::queue<int> q;

    visited[src] = true;
    q.push(src);

    bool found = false;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == dst) {
            found = true;
            break;
        }
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    if (!found) return {};
    std::vector<int> path;
    for (int cur = dst; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

bool Graph::dfsCycle(int u, std::vector<int>& state) const {
    state[u] = 1; // 1 = en curso (en la pila de recursión)
    for (int v : adj[u]) {
        if (state[v] == 1) return true; // Arista de retroceso -> ciclo detectado
        if (state[v] == 0 && dfsCycle(v, state)) return true;
    }
    state[u] = 2; // 2 = completado
    return false;
}

bool Graph::hasCycleDirected() const {
    std::vector<int> state(n, 0);
    for (int i = 0; i < n; ++i) {
        if (state[i] == 0 && dfsCycle(i, state)) {
            return true;
        }
    }
    return false;
}

void Graph::dfsOrder(int u, std::vector<bool>& visited, std::vector<int>& order) const {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfsOrder(v, visited, order);
        }
    }
    order.push_back(u); // Orden posterior (npost)
}

void Graph::dfsComponent(int u, std::vector<bool>& visited, std::vector<int>& comp,
                         const std::vector<std::vector<int>>& g) const {
    visited[u] = true;
    comp.push_back(u);
    for (int v : g[u]) {
        if (!visited[v]) {
            dfsComponent(v, visited, comp, g);
        }
    }
}

std::vector<std::vector<int>> Graph::stronglyConnectedComponents() const {
    std::vector<bool> visited(n, false);
    std::vector<int> order;
    order.reserve(n);

    // Paso 1: DFS sobre G para obtener el orden posterior
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            dfsOrder(i, visited, order);
        }
    }

    // Paso 2: DFS sobre G' empezando por el nodo con mayor npost
    std::fill(visited.begin(), visited.end(), false);
    std::vector<std::vector<int>> sccs;
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int u = *it;
        if (!visited[u]) {
            std::vector<int> comp;
            dfsComponent(u, visited, comp, rev_adj);
            sccs.push_back(std::move(comp));
        }
    }
    return sccs;
}

std::vector<std::vector<int>> Graph::weaklyConnectedComponents() const {
    std::vector<bool> visited(n, false);
    std::vector<std::vector<int>> wccs;
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            std::vector<int> comp;
            dfsComponent(i, visited, comp, undirected_adj);
            wccs.push_back(std::move(comp));
        }
    }
    return wccs;
}
