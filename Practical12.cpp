/* Practical 12: Travelling Salesman Problem using Dynamic Programming */
#include <stdio.h>

#define MAX 15
#define INF 999999

int n, cost[MAX][MAX];
int dp[1 << MAX][MAX];          /* dp[mask][i] = min cost visiting 'mask', ending at i */
int parentCity[1 << MAX][MAX];

int main()
{
    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter the cost matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);

    int full = 1 << n;
    for (int mask = 0; mask < full; mask++)
        for (int i = 0; i < n; i++) {
            dp[mask][i] = INF;
            parentCity[mask][i] = -1;
        }

    dp[1][0] = 0;   /* start at city 0 */

    for (int mask = 1; mask < full; mask++) {
        if (!(mask & 1)) continue;
        for (int last = 0; last < n; last++) {
            if (!(mask & (1 << last)) || dp[mask][last] == INF) continue;
            for (int next = 0; next < n; next++) {
                if (mask & (1 << next)) continue;
                int newMask = mask | (1 << next);
                int newCost = dp[mask][last] + cost[last][next];
                if (newCost < dp[newMask][next]) {
                    dp[newMask][next] = newCost;
                    parentCity[newMask][next] = last;
                }
            }
        }
    }

    /* return to city 0 */
    int minCost = INF, lastCity = -1;
    for (int i = 1; i < n; i++) {
        int c = dp[full - 1][i] + cost[i][0];
        if (c < minCost) {
            minCost = c;
            lastCity = i;
        }
    }

    /* rebuild the path */
    int path[MAX + 1], idx = n - 1, mask = full - 1, cur = lastCity;
    while (cur != -1) {
        path[idx--] = cur;
        int prev = parentCity[mask][cur];
        mask ^= (1 << cur);
        cur = prev;
    }

    printf("\nOptimal tour: ");
    for (int i = 0; i < n; i++)
        printf("%d -> ", path[i]);
    printf("0\n");
    printf("Minimum cost = %d\n", minCost);
    return 0;
}
