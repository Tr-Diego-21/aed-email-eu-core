# Análisis de la red de comunicaciones Email-Eu-core mediante algoritmos de grafos

Proyecto para la Actividad del Tema 4 (Algoritmos y Estructuras de Datos).

## Objetivo
Analizar la estructura de las comunicaciones internas de una institución europea utilizando el grafo dirigido **Email-Eu-core** (1.005 nodos, 25.571 aristas dirigidas y 42 departamentos), aplicando recorridos y algoritmos de conectividad en C++.

## Algoritmos implementados (en `src/Graph.cpp`)
1. **Alcanzabilidad (DFS):** verifica si un mensaje enviado desde un nodo origen puede llegar a un nodo destino.
2. **Cadena mínima de intermediarios (BFS):** calcula el camino con menor número de saltos entre dos nodos.
3. **Detección de ciclos (DFS dirigido):** determina si existen ciclos de comunicación en el grafo dirigido.
4. **Componentes fuertemente conexas (Kosaraju / 2 DFS con grafo invertido):** identifica grupos donde todos los miembros pueden alcanzarse mutuamente siguiendo la dirección de los correos.
5. **Componentes débilmente conexas (DFS no dirigido):** identifica grupos conectados ignorando la dirección de las aristas.

## Estructura del proyecto
- `data/`: archivos del dataset (`email-Eu-core.txt` y `email-Eu-core-department-labels.txt`).
- `scripts/prepare_data.py`: script en Python que valida y genera `data/graph_input.txt`.
- `src/`: implementación en C++17 (`Graph.hpp`, `Graph.cpp`, `main.cpp`).
- `results/`: resultados exportados en CSV (por ejemplo `scc_sizes.csv`).
- `CMakeLists.txt` y `Makefile`: configuración para compilar en CLion o desde terminal.

## Cómo ejecutar en CLion
1. Abrir la carpeta `aed-email-eu-core` en CLion.
2. En el **Terminal** inferior de CLion, ejecutar:
   ```bash
   python3 scripts/prepare_data.py
   ```
3. En **Edit Configurations...** (arriba a la derecha, junto al botón Run), configurar **Working directory** apuntando a la carpeta raíz `aed-email-eu-core`.
4. Pulsar **Run (▶)**.

## Cómo ejecutar desde terminal (con `make`)
```bash
python3 scripts/prepare_data.py
make
./email_graphs data/graph_input.txt
```
