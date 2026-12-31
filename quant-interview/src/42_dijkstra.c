/*
 * 42 Dijkstra 最短路（机房/线路延迟、路由）
 * 暴力：Bellman-Ford 松弛 n-1 轮，O(VE)。
 * 优化：非负权用堆优化 Dijkstra，O((V+E) log V)。本实现用邻接矩阵 + 朴素选点，便于对照。
 */
#include "qi_test.h"
#include <limits.h>

#define NMAX 32
#define INF (INT_MAX / 4)

static void bellman(int n, int w[NMAX][NMAX], int src, int *dist) {
    for (int i = 0; i < n; i++) dist[i] = INF;
    dist[src] = 0;
    for (int it = 0; it < n - 1; it++) {
        int changed = 0;
        for (int u = 0; u < n; u++) {
            if (dist[u] >= INF) continue;
            for (int v = 0; v < n; v++) {
                if (w[u][v] >= INF) continue;
                if (dist[u] + w[u][v] < dist[v]) {
                    dist[v] = dist[u] + w[u][v];
                    changed = 1;
                }
            }
        }
        if (!changed) break;
    }
}

static void dijkstra(int n, int w[NMAX][NMAX], int src, int *dist) {
    int vis[NMAX] = {0};
    for (int i = 0; i < n; i++) dist[i] = INF;
    dist[src] = 0;
    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!vis[i] && (u < 0 || dist[i] < dist[u])) u = i;
        }
        if (u < 0 || dist[u] >= INF) break;
        vis[u] = 1;
        for (int v = 0; v < n; v++) {
            if (w[u][v] >= INF) continue;
            if (dist[u] + w[u][v] < dist[v]) dist[v] = dist[u] + w[u][v];
        }
    }
}

int main(void) {
    int w[NMAX][NMAX];
    int n = 5;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) w[i][j] = i == j ? 0 : INF;
    /* 0-1:4, 0-2:1, 2-1:2, 1-3:1, 2-3:5, 3-4:3 */
    w[0][1] = 4;
    w[0][2] = 1;
    w[2][1] = 2;
    w[1][3] = 1;
    w[2][3] = 5;
    w[3][4] = 3;
    int db[NMAX], dd[NMAX];
    bellman(n, w, 0, db);
    dijkstra(n, w, 0, dd);
    for (int i = 0; i < n; i++) QI_EQ_INT(db[i], dd[i]);
    QI_EQ_INT(dd[0], 0);
    QI_EQ_INT(dd[1], 3);
    QI_EQ_INT(dd[2], 1);
    QI_EQ_INT(dd[3], 4);
    QI_EQ_INT(dd[4], 7);

    /* 不可达 */
    n = 3;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) w[i][j] = i == j ? 0 : INF;
    w[0][1] = 2;
    dijkstra(n, w, 0, dd);
    bellman(n, w, 0, db);
    QI_EQ_INT(dd[2], INF);
    QI_EQ_INT(db[2], dd[2]);
    return qi_report("42_dijkstra");
}
