#include <stdio.h>

#define N   5
#define INF 99

int main() {
    int adj[N][8] = {0};          // rows padded to 8 words, 0 = no edge
    int dist[N];
    int visited[N] = {0};

    adj[0][1] = adj[1][0] = 4;
    adj[0][2] = adj[2][0] = 1;
    adj[1][2] = adj[2][1] = 2;
    adj[1][3] = adj[3][1] = 1;
    adj[2][3] = adj[3][2] = 5;
    adj[3][4] = adj[4][3] = 3;

    for (int i = 0; i < N; i++)
        dist[i] = INF;
    dist[0] = 0;                  // source = node 0

    for (int iter = 0; iter < N; iter++) {
        int best = 100, u = 0;
        for (int i = 0; i < N; i++) {            // closest unvisited node
            if (!visited[i] && dist[i] < best) {
                best = dist[i];
                u = i;
            }
        }
        visited[u] = 1;
        for (int v = 0; v < N; v++) {            // relax edges of u
            int w = adj[u][v];
            if (w != 0 && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
        }
    }

    for (int i = 0; i < N; i++)
        printf("dist[%d] = %d\n", i, dist[i]);
    return 0;
}