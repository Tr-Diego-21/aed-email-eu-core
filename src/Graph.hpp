#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <vector>

class Graph {
private:
    int n; // Número de vértices (0 .. n-1)
    int m; // Número de aristas dirigidas
    std::vector<std::vector<int>> adj;            // Listas de adyacencia de G
    std::vector<std::vector<int>> rev_adj;        // Listas de adyacencia de G' (grafo invertido)
    std::vector<std::vector<int>> undirected_adj; // Listas para la versión no dirigida

    void dfsReach(int u, std::vector<bool>& visited) const;
    bool dfsCycle(int u, std::vector<int>& state) const;
    void dfsOrder(int u, std::vector<bool>& visited, std::vector<int>& order) const;
    void dfsComponent(int u, std::vector<bool>& visited, std::vector<int>& comp,
                      const std::vector<std::vector<int>>& g) const;

public:
    explicit Graph(int num_nodes);

    void addEdge(int u, int v);
    int numNodes() const { return n; }
    int numEdges() const { return m; }

    // 1. Propagación de la información: ¿A puede alcanzar a B? (DFS)
    bool isReachableDFS(int src, int dst) const;
    std::vector<int> reachableNodesDFS(int src) const;

    // 2. Cadena mínima de intermediarios entre A y B (BFS)
    // Devuelve el camino completo (vacío si B no es alcanzable desde A)
    std::vector<int> shortestPathBFS(int src, int dst) const;

    // 3. Detección de ciclos en grafo dirigido (DFS con 3 estados)
    bool hasCycleDirected() const;

    // 4. Componentes fuertemente conexas (2 recorridos DFS con grafo invertido / Kosaraju)
    std::vector<std::vector<int>> stronglyConnectedComponents() const;

    // 5. Componentes débilmente conexas (DFS sobre la versión no dirigida)
    std::vector<std::vector<int>> weaklyConnectedComponents() const;

    static Graph loadFromFile(const std::string& filename);
};

#endif
