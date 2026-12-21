from collections import Counter, defaultdict, deque
from pathlib import Path
import matplotlib.pyplot as plt
import numpy as np

DATA_DIR = Path("data")
RESULTS_DIR = Path("results")
RESULTS_DIR.mkdir(exist_ok=True)


def cargar_datos():
    edges = []
    nodes = set()
    with (DATA_DIR / "email-Eu-core.txt").open("r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line and not line.startswith("#"):
                u, v = map(int, line.split())
                edges.append((u, v))
                nodes.update((u, v))

    depts = {}
    with (DATA_DIR / "email-Eu-core-department-labels.txt").open("r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line and not line.startswith("#"):
                u, d = map(int, line.split())
                depts[u] = d
                nodes.add(u)

    n = max(nodes) + 1
    adj = [[] for _ in range(n)]
    rev_adj = [[] for _ in range(n)]
    for u, v in edges:
        adj[u].append(v)
        rev_adj[v].append(u)

    return n, edges, depts, adj, rev_adj


def calcular_scc(n, adj, rev_adj):
    visited = [False] * n
    order = []
    for start in range(n):
        if not visited[start]:
            stack = [(start, 0)]
            visited[start] = True
            while stack:
                u, idx = stack[-1]
                if idx < len(adj[u]):
                    stack[-1] = (u, idx + 1)
                    v = adj[u][idx]
                    if not visited[v]:
                        visited[v] = True
                        stack.append((v, 0))
                else:
                    stack.pop()
                    order.append(u)

    visited = [False] * n
    sccs = []
    for start in reversed(order):
        if not visited[start]:
            comp = []
            stack = [start]
            visited[start] = True
            while stack:
                u = stack.pop()
                comp.append(u)
                for v in rev_adj[u]:
                    if not visited[v]:
                        visited[v] = True
                        stack.append(v)
            sccs.append(comp)

    sccs.sort(key=len, reverse=True)
    return sccs


def main():
    n, edges, depts, adj, rev_adj = cargar_datos()
    print(f"Nodos: {n}, Aristas: {len(edges)}, Departamentos: {len(set(depts.values()))}")

    # 1. Aristas intra vs inter-departamento
    intra = sum(1 for u, v in edges if depts[u] == depts[v])
    inter = len(edges) - intra
    print(f"Intra-departamento: {intra} ({intra / len(edges) * 100:.2f}%)")
    print(f"Inter-departamento: {inter} ({inter / len(edges) * 100:.2f}%)")

    # 2. Distancias minimas BFS (todos contra todos)
    intra_dists = Counter()
    inter_dists = Counter()
    intra_vals = []
    inter_vals = []

    for s in range(n):
        dist = [-1] * n
        dist[s] = 0
        q = deque([s])
        while q:
            u = q.popleft()
            for v in adj[u]:
                if dist[v] == -1:
                    dist[v] = dist[u] + 1
                    q.append(v)

        for t in range(n):
            if s != t and dist[t] != -1:
                if depts[s] == depts[t]:
                    intra_dists[dist[t]] += 1
                    intra_vals.append(dist[t])
                else:
                    inter_dists[dist[t]] += 1
                    inter_vals.append(dist[t])

    print(f"Media BFS intra-departamento: {np.mean(intra_vals):.2f} saltos")
    print(f"Media BFS inter-departamento: {np.mean(inter_vals):.2f} saltos")

    # Grafico 1: Distribucion de caminos minimos BFS
    hops = np.arange(1, 8)
    pct_intra = [intra_dists[h] / len(intra_vals) * 100 for h in hops]
    pct_inter = [inter_dists[h] / len(inter_vals) * 100 for h in hops]

    fig, ax = plt.subplots(figsize=(9, 5), dpi=200)
    w = 0.38
    ax.bar(hops - w / 2, pct_intra, width=w, color="#0072b2",
        label=f"Mismo departamento (media: {np.mean(intra_vals):.2f})")
    ax.bar(hops + w / 2, pct_inter, width=w, color="#999999",
        label=f"Distinto departamento (media: {np.mean(inter_vals):.2f})")
    ax.set_xticks(hops)
    ax.set_xlabel("Saltos (camino minimo BFS)")
    ax.set_ylabel("Pares alcanzables (%)")
    ax.set_title("Distribucion de caminos minimos BFS por departamento")
    ax.legend(frameon=False)
    ax.spines["top"].set_visible(False)
    ax.spines["right"].set_visible(False)
    fig.tight_layout()
    fig.savefig(RESULTS_DIR / "grafico_bfs_departamentos.png")
    plt.close(fig)

    # 3. Cohesion interna de los 10 departamentos mas grandes
    dept_nodes = defaultdict(list)
    for u, d in depts.items():
        dept_nodes[d].append(u)

    dept_out = Counter()
    dept_intra = Counter()
    for u, v in edges:
        dept_out[depts[u]] += 1
        if depts[u] == depts[v]:
            dept_intra[depts[u]] += 1

    top10 = sorted(dept_nodes.items(), key=lambda item: len(item[1]), reverse=True)[:10]
    cohesion_rows = []
    for d, members in top10:
        pct = (dept_intra[d] / dept_out[d] * 100) if dept_out[d] > 0 else 0
        cohesion_rows.append((f"Dept. {d} ({len(members)})", pct))
    cohesion_rows.sort(key=lambda item: item[1])

    # Grafico 2: Cohesion interna
    labels_g2 = [row[0] for row in cohesion_rows]
    values_g2 = [row[1] for row in cohesion_rows]

    fig, ax = plt.subplots(figsize=(9, 5.5), dpi=200)
    ax.barh(labels_g2, values_g2, color="#0072b2", height=0.6)
    ax.axvline(intra / len(edges) * 100, color="#8a8a8a", linestyle="--",
        label=f"Media global ({intra / len(edges) * 100:.1f}%)")
    ax.set_xlabel("Correos salientes al mismo departamento (%)")
    ax.set_title("Cohesion interna en los 10 departamentos mas grandes")
    ax.legend(frameon=False)
    ax.spines["top"].set_visible(False)
    ax.spines["right"].set_visible(False)
    fig.tight_layout()
    fig.savefig(RESULTS_DIR / "grafico_cohesion_departamentos.png")
    plt.close(fig)

    # 4. Participacion en la SCC gigante
    sccs = calcular_scc(n, adj, rev_adj)
    giant_scc = set(sccs[0])
    print(f"SCC gigante: {len(giant_scc)}/{n} nodos ({len(giant_scc) / n * 100:.1f}%)")

    scc_rows = []
    for d, members in top10:
        in_scc = sum(1 for u in members if u in giant_scc)
        out_scc = len(members) - in_scc
        scc_rows.append((f"Dept. {d}", in_scc, out_scc, len(members)))
    scc_rows.sort(key=lambda item: item[3])

    labels_g3 = [row[0] for row in scc_rows]
    in_vals = np.array([row[1] for row in scc_rows])
    out_vals = np.array([row[2] for row in scc_rows])

    fig, ax = plt.subplots(figsize=(9, 5.5), dpi=200)
    ax.barh(labels_g3, in_vals, color="#0072b2", height=0.6, label="En la SCC gigante")
    ax.barh(labels_g3, out_vals, left=in_vals, color="#bdbdbd", height=0.6, label="Fuera de la SCC gigante")
    ax.set_xlabel("Numero de miembros")
    ax.set_title("Miembros en la SCC gigante en los 10 departamentos mas grandes")
    ax.legend(frameon=False)
    ax.spines["top"].set_visible(False)
    ax.spines["right"].set_visible(False)
    fig.tight_layout()
    fig.savefig(RESULTS_DIR / "grafico_scc_departamentos.png")
    plt.close(fig)

    print("Listo: graficos guardados en results/")


if __name__ == "__main__":
    main()
