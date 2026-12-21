from pathlib import Path

DATA_DIR = Path("data")
EDGES_FILE = DATA_DIR / "email-Eu-core.txt"
DEPTS_FILE = DATA_DIR / "email-Eu-core-department-labels.txt"
OUT_FILE = DATA_DIR / "graph_input.txt"


def main():
    edges = []
    nodes = set()

    with EDGES_FILE.open("r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            u, v = map(int, line.split())
            edges.append((u, v))
            nodes.add(u)
            nodes.add(v)

    depts = {}
    if DEPTS_FILE.exists():
        with DEPTS_FILE.open("r", encoding="utf-8") as f:
            for line in f:
                line = line.strip()
                if not line or line.startswith("#"):
                    continue
                u, d = map(int, line.split())
                depts[u] = d
                nodes.add(u)

    n_nodes = max(nodes) + 1 if nodes else 0
    with OUT_FILE.open("w", encoding="utf-8") as out:
        out.write(f"{n_nodes} {len(edges)}\n")
        for u, v in edges:
            out.write(f"{u} {v}\n")

    print(f"Nodos totales: {n_nodes}")
    print(f"Aristas dirigidas: {len(edges)}")
    print(f"Departamentos distintos: {len(set(depts.values()))}")
    print(f"Archivo listo para C++ guardado en: {OUT_FILE}")


if __name__ == "__main__":
    main()
