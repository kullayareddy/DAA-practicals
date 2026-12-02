/* Practical 9: Implement Prim's Algorithm (Minimum Spanning Tree) */
#include <stdio.h>
#include <limits.h>

#define MAX 20

int minKey(int key[], int inMST[], int n)
{
    int min = INT_MAX, minIndex = -1;
    for (int v = 0; v < n; v++)
        if (!inMST[v] && key[v] < min) {
            min = key[v];
            minIndex = v;
        }
    return minIndex;
}

void primMST(int graph[MAX][MAX], int n)
{
    int parent[MAX], key[MAX], inMST[MAX];
    int totalCost = 0;

    for (int i = 0; i < n; i++) {
        key[i] = INT_MAX;
        inMST[i] = 0;
    }
    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < n - 1; count++) {
        int u = minKey(key, inMST, n);
        inMST[u] = 1;

        for (int v = 0; v < n; v++)
            if (graph[u][v] && !inMST[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
    }

    printf("\nEdges in Minimum Spanning Tree:\n");
    printf("Edge \tWeight\n");
    for (int i = 1; i < n; i++) {
        printf("%d - %d \t%d\n", parent[i], i, graph[i][parent[i]]);
        totalCost += graph[i][parent[i]];
    }
    printf("Total cost of MST = %d\n", totalCost);
}

int main()
{
    int n, graph[MAX][MAX];

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter the adjacency matrix (0 if no edge):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    primMST(graph, n);
    return 0;
}
