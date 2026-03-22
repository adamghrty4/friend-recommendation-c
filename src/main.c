#include <stdio.h>

#define N 25
#define K 3

void init_graph(int adj[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            adj[i][j] = 0;
}

void add_edge(int adj[N][N], int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1;
}

int common_neighbors(int adj[N][N], int u, int v) {
    int count = 0;
    for (int i = 0; i < N; i++)
        if (adj[u][i] && adj[v][i])
            count++;
    return count;
}

float jaccard(int adj[N][N], int u, int v) {
    int inter = 0, uni = 0;
    for (int i = 0; i < N; i++) {
        if (adj[u][i] || adj[v][i]) {
            uni++;
            if (adj[u][i] && adj[v][i])
                inter++;
        }
    }
    return (uni == 0) ? 0.0 : (float)inter / uni;
}

void recommend(int adj[N][N], int u) {
    float scores[N];
    int users[N];

    for (int i = 0; i < N; i++) {
        scores[i] = -1;
        users[i] = i;
    }

    for (int v = 0; v < N; v++)
        if (v != u && !adj[u][v])
            scores[v] = jaccard(adj, u, v);

    // Tri à bulles décroissant
    for (int i = 0; i < N - 1; i++)
        for (int j = i + 1; j < N; j++)
            if (scores[j] > scores[i]) {
                float s = scores[i];
                scores[i] = scores[j];
                scores[j] = s;
                int t = users[i];
                users[i] = users[j];
                users[j] = t;
            }

    printf("Recommandations pour l'utilisateur %d :\n", u);
    int c = 0;
    for (int i = 0; i < N && c < K; i++)
        if (scores[i] > 0) {
            printf("Utilisateur %d (%.2f)\n", users[i], scores[i]);
            c++;
        }
    if (c == 0)
        printf("Aucune recommandation.\n");
}

int main() {
    int adj[N][N];
    init_graph(adj);

    // Ajout manuel des arêtes (environ 50)
    add_edge(adj, 0, 1);
    add_edge(adj, 0, 2);
    add_edge(adj, 0, 3);
    add_edge(adj, 0, 4);
    add_edge(adj, 1, 2);
    add_edge(adj, 1, 5);
    add_edge(adj, 1, 6);
    add_edge(adj, 2, 7);
    add_edge(adj, 2, 8);
    add_edge(adj, 3, 4);
    add_edge(adj, 3, 9);
    add_edge(adj, 4, 10);
    add_edge(adj, 5, 6);
    add_edge(adj, 5, 11);
    add_edge(adj, 6, 12);
    add_edge(adj, 7, 8);
    add_edge(adj, 7, 13);
    add_edge(adj, 8, 14);
    add_edge(adj, 9, 10);
    add_edge(adj, 9, 15);
    add_edge(adj, 10, 16);
    add_edge(adj, 11, 12);
    add_edge(adj, 11, 17);
    add_edge(adj, 12, 18);
    add_edge(adj, 13, 14);
    add_edge(adj, 13, 19);
    add_edge(adj, 14, 20);
    add_edge(adj, 15, 16);
    add_edge(adj, 15, 21);
    add_edge(adj, 16, 22);
    add_edge(adj, 17, 18);
    add_edge(adj, 17, 23);
    add_edge(adj, 18, 24);
    add_edge(adj, 19, 20);
    add_edge(adj, 19, 21);
    add_edge(adj, 20, 22);
    add_edge(adj, 21, 22);
    add_edge(adj, 23, 24);

    // Quelques arêtes supplémentaires pour connecter les groupes
    add_edge(adj, 0, 5);
    add_edge(adj, 2, 10);
    add_edge(adj, 4, 14);
    add_edge(adj, 6, 15);
    add_edge(adj, 8, 18);
    add_edge(adj, 9, 20);
    add_edge(adj, 11, 22);
    add_edge(adj, 13, 24);
    add_edge(adj, 16, 23);
    add_edge(adj, 17, 19);
    add_edge(adj, 21, 23);
    add_edge(adj, 22, 24);
    add_edge(adj, 1, 12);
    add_edge(adj, 3, 7);
    add_edge(adj, 5, 9);

    // Recommandations pour deux utilisateurs
    recommend(adj, 0);
    recommend(adj, 12);

    return 0;
}
