#include "Graph.hpp"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <utility>
#include <vector>

int main(int argc, char *argv[]) {
    std::string input_file = (argc > 1) ? argv[1] : "data/graph_input.txt";

    try {
        Graph g = Graph::loadFromFile(input_file);
        std::cout << "Grafo cargado: " << g.numNodes() << " nodos, "
                << g.numEdges() << " aristas dirigidas.\n\n";

        // 1 y 2. Alcanzabilidad (DFS) y cadena mínima (BFS) entre nodo 0 y nodo 100
        int src = 0, dst = 100;
        auto t1 = std::chrono::high_resolution_clock::now();
        bool reach = g.isReachableDFS(src, dst);
        auto t2 = std::chrono::high_resolution_clock::now();
        auto dfs_us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

        t1 = std::chrono::high_resolution_clock::now();
        auto path = g.shortestPathBFS(src, dst);
        t2 = std::chrono::high_resolution_clock::now();
        auto bfs_us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

        std::cout << "[DFS] ¿El nodo " << dst << " es alcanzable desde " << src << "? "
                << (reach ? "SI" : "NO") << " (" << dfs_us << " us)\n";
        std::cout << "[BFS] Cadena mínima " << src << " -> " << dst << ": ";
        if (path.empty()) {
            std::cout << "sin camino";
        } else {
            std::cout << (path.size() - 1) << " saltos (";
            for (size_t i = 0; i < path.size(); ++i) {
                std::cout << path[i] << (i + 1 < path.size() ? " -> " : "");
            }
            std::cout << ")";
        }
        std::cout << " (" << bfs_us << " us)\n\n";

        // 3. Detección de ciclos en grafo dirigido
        t1 = std::chrono::high_resolution_clock::now();
        bool has_cycle = g.hasCycleDirected();
        t2 = std::chrono::high_resolution_clock::now();
        auto cyc_us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
        std::cout << "[DFS Ciclos] ¿El grafo contiene ciclos? "
                << (has_cycle ? "SI" : "NO") << " (" << cyc_us << " us)\n\n";

        // 4. Componentes fuertemente conexas (SCC)
        t1 = std::chrono::high_resolution_clock::now();
        auto sccs = g.stronglyConnectedComponents();
        t2 = std::chrono::high_resolution_clock::now();
        auto scc_us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

        std::sort(sccs.begin(), sccs.end(),
                  [](const auto &a, const auto &b) { return a.size() > b.size(); });
        std::cout << "[SCC] Componentes fuertemente conexas encontradas: " << sccs.size()
                << " (tamaño máximo: " << (sccs.empty() ? 0 : sccs[0].size())
                << ") (" << scc_us << " us)\n";

        // Exportar tamaños de SCC para análisis y gráficos en Python
        std::ofstream csv("results/scc_sizes.csv");
        if (csv.is_open()) {
            csv << "scc_id,size\n";
            for (size_t i = 0; i < sccs.size(); ++i) {
                csv << i << "," << sccs[i].size() << "\n";
            }
        }

        // 5. Componentes débilmente conexas (WCC)
        t1 = std::chrono::high_resolution_clock::now();
        auto wccs = g.weaklyConnectedComponents();
        t2 = std::chrono::high_resolution_clock::now();
        auto wcc_us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

        std::sort(wccs.begin(), wccs.end(),
                  [](const auto &a, const auto &b) { return a.size() > b.size(); });
        std::cout << "[WCC] Componentes débilmente conexas encontradas: " << wccs.size()
                << " (tamaño máximo: " << (wccs.empty() ? 0 : wccs[0].size())
                << ") (" << wcc_us << " us)\n";

        // 6. Comparación de tiempos DFS vs BFS entre varias parejas (origen -> destino)
        std::vector<std::pair<int, int> > pares = {
            {0, 100},
            {0, 250},
            {14, 500},
            {100, 750},
            {250, 800},
            {0, 999}
        };

        const int REPETICIONES = 100;
        std::ofstream csv_pares("results/tiempos_pares.csv");
        if (csv_pares.is_open()) {
            csv_pares << "origen,destino,alcanzable,saltos,tiempo_dfs_us,tiempo_bfs_us\n";
        }

        std::cout << "\n--- Comparación de tiempos DFS vs BFS (" << REPETICIONES << " repeticiones) ---\n";
        for (const auto &par: pares) {
            int p_src = par.first;
            int p_dst = par.second;

            bool alcanzable = false;
            auto tp1 = std::chrono::high_resolution_clock::now();
            for (int r = 0; r < REPETICIONES; ++r) {
                alcanzable = g.isReachableDFS(p_src, p_dst);
            }
            auto tp2 = std::chrono::high_resolution_clock::now();
            double dfs_medio_us = std::chrono::duration<double, std::micro>(tp2 - tp1).count() / REPETICIONES;

            std::vector<int> camino;
            auto tp3 = std::chrono::high_resolution_clock::now();
            for (int r = 0; r < REPETICIONES; ++r) {
                camino = g.shortestPathBFS(p_src, p_dst);
            }
            auto tp4 = std::chrono::high_resolution_clock::now();
            double bfs_medio_us = std::chrono::duration<double, std::micro>(tp4 - tp3).count() / REPETICIONES;

            int saltos = camino.empty() ? -1 : static_cast<int>(camino.size()) - 1;

            std::cout << p_src << " -> " << p_dst
                    << " | alcanzable: " << (alcanzable ? "SI" : "NO")
                    << " | saltos: " << saltos
                    << " | DFS medio: " << dfs_medio_us << " us"
                    << " | BFS medio: " << bfs_medio_us << " us\n";

            if (csv_pares.is_open()) {
                csv_pares << p_src << "," << p_dst << "," << (alcanzable ? 1 : 0) << ","
                        << saltos << "," << dfs_medio_us << "," << bfs_medio_us << "\n";
            }
        }
        std::cout << "Resultados exportados a results/tiempos_pares.csv\n";
    } catch (const std::exception &ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
