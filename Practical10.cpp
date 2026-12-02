/* Practical 10: Implement Kruskal's Algorithm (Minimum Spanning Tree) */
#include <stdio.h>

#define MAX 50

struct Edge {
    int src, dest, weight;
};

int parent[MAX];

int find(int i)
{
    while (parent[i] != i)
        i = parent[i];
    return i;
}

void unionSet(int a, int b)
{
    parent[find(a)] = find(b);
}

void sortEdges(struct Edge e[], int m)
{
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - i - 1; j++)
            if (e[j].weight > e[j + 1].weight) {
                struct Edge t = e[j];
                e[j] = e[j + 1];
                e[j + 1] = t;
            }
}

int main()
{
    int n, m, count = 0, totalCost = 0;
    struct Edge edges[MAX], result[MAX];

    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter number of edges: ");
    scanf("%d", &m);

    printf("Enter each edge as: source destination weight\n");
    for (int i = 0; i < m; i++)
        scanf("%d %d %d", &edges[i].src, &edges[i].dest, &edges[i].weight);

    for (int i = 0; i < n; i++)
        parent[i] = i;

    sortEdges(edges, m);

    for (int i = 0; i < m && count < n - 1; i++) {
        int u = edges[i].src;
        int v = edges[i].dest;

        if (find(u) != find(v)) {      /* no cycle is formed */
            result[count++] = edges[i];
            totalCost += edges[i].weight;
            unionSet(u, v);
        }
    }

    printf("\nEdges in Minimum Spanning Tree:\n");
    printf("Edge \tWeight\n");
    for (int i = 0; i < count; i++)
        printf("%d - %d \t%d\n", result[i].src, result[i].dest, result[i].weight);
    printf("Total cost of MST = %d\n", totalCost);

    return 0;
}
