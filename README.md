# 🤝 Friend Recommendation System — Graph Algorithm in C

> Academic project (PFM — Projet de Fin de Module) | Université Abdelmalek Essaâdi, FST Tanger  
> **Authors:** Adam Gouchi · Zakariya Amarmouch · Saad Andaloussi · Mohamed El Idrissi El Bouzidi · Zakaria Latouche

---

## 📋 Overview

A **friend recommendation engine** implemented in C, using **graph theory** and the **Jaccard similarity coefficient**. The system models a social network as an undirected graph (adjacency matrix) and recommends new connections based on shared mutual friends.

This is a from-scratch implementation — no external libraries. Everything from graph construction to similarity ranking is built in pure C.

---

## 🧠 How It Works

The algorithm follows three steps:

1. **Build the graph** — users are nodes (N=25), friendships are undirected edges stored in an adjacency matrix
2. **Compute Jaccard similarity** — for each pair of non-connected users, calculate how many mutual friends they share relative to their combined network
3. **Rank and recommend** — sort candidates by score (bubble sort, descending) and return the top K=3 recommendations

### Jaccard Similarity Formula

```
Jaccard(u, v) = |Neighbors(u) ∩ Neighbors(v)| / |Neighbors(u) ∪ Neighbors(v)|
```

A score of `1.0` means identical friend circles. A score of `0.0` means no common connections.

---

## 📊 Example Output

```
Recommandations pour l'utilisateur 0 :
Utilisateur 6 (0.43)
Utilisateur 11 (0.33)
Utilisateur 9 (0.29)

Recommandations pour l'utilisateur 12 :
Utilisateur 5 (0.50)
Utilisateur 17 (0.33)
Utilisateur 0 (0.25)
```

---

## 🗂️ Project Structure

```
friend-recommendation-c/
├── src/
│   └── main.c                  # Full implementation (graph + Jaccard + recommender)
├── docs/
│   ├── rapport_graphe.pdf      # Full project report
│   └── presentation.html       # Interactive graph visualization
├── Makefile                    # Build instructions
└── README.md
```

---

## 🛠️ Implementation Details

### Key Functions

| Function | Description |
|---|---|
| `init_graph(adj)` | Initializes the N×N adjacency matrix to 0 |
| `add_edge(adj, u, v)` | Adds a bidirectional edge between users u and v |
| `common_neighbors(adj, u, v)` | Counts shared friends between u and v |
| `jaccard(adj, u, v)` | Returns Jaccard similarity score (float 0.0–1.0) |
| `recommend(adj, u)` | Prints top-K recommendations for user u |

### Data Structure

```c
#define N 25    // Number of users (nodes)
#define K 3     // Number of recommendations to return

int adj[N][N];  // Adjacency matrix — adj[u][v] = 1 if u and v are friends
```

The graph contains ~53 edges connecting 25 users across several overlapping clusters, making it realistic enough to produce meaningful recommendations.

---

## 🚀 Getting Started

### Prerequisites
- GCC or any C99-compatible compiler

### Compile & Run

```bash
# Clone the repository
git clone https://github.com/adamghrty4/friend-recommendation-c.git
cd friend-recommendation-c

# Compile
gcc src/main.c -o recommend -lm

# Or with Makefile
make

# Run
./recommend
```

---

## 📈 Algorithm Complexity

| Operation | Complexity |
|---|---|
| Graph initialization | O(N²) |
| Jaccard computation (single pair) | O(N) |
| Jaccard for all candidates | O(N²) |
| Sorting candidates | O(N²) — bubble sort |
| Full recommendation for one user | O(N²) |

For large-scale social networks, this approach would be replaced with sparse matrix representations and optimized similarity algorithms. This implementation is designed for clarity and academic demonstration.

---

## 🌐 Visualization

The project includes an interactive HTML visualization (`docs/presentation.html`) that renders the social graph — nodes represent users, edges represent friendships, and recommended connections are highlighted.

Open it directly in any browser:
```bash
open docs/presentation.html
```

---

## 👥 Authors

| Name | GitHub |
|---|---|
| Adam Gouchi | [@adamghrty4](https://github.com/adamghrty4) |
| Zakariya Amarmouch | — |
| Saad Andaloussi | — |
| Mohamed El Idrissi El Bouzidi | — |
| Zakaria Latouche | — |

---

## 📚 Academic Context

- **Module:** Structures de Données / Algorithmique (C)
- **Concept:** Graph theory, social network analysis, similarity metrics
- **Level:** L3 — Data Analytics
- **Institution:** FST Tanger, Université Abdelmalek Essaâdi
- **Year:** 2025–2026
