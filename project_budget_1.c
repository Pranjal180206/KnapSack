#include <stdio.h>
#include <string.h>

#define MAX 20

char name[MAX][30];
int  cost[MAX], profit[MAX];
int  n, budget;

void fractional_knapsack() {
    char  fname[MAX][30];
    int   fcost[MAX], fprofit[MAX];
    double ratio[MAX];

    for (int i = 0; i < n; i++) {
        strcpy(fname[i], name[i]);
        fcost[i]   = cost[i];
        fprofit[i] = profit[i];
        ratio[i]   = (double)profit[i] / cost[i];
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (ratio[j] < ratio[j + 1]) {
                double tr = ratio[j];   ratio[j]   = ratio[j+1];   ratio[j+1]   = tr;
                int    tc = fcost[j];   fcost[j]   = fcost[j+1];   fcost[j+1]   = tc;
                int    tp = fprofit[j]; fprofit[j] = fprofit[j+1]; fprofit[j+1] = tp;
                char   tn[30];
                strcpy(tn, fname[j]); strcpy(fname[j], fname[j+1]); strcpy(fname[j+1], tn);
            }
        }
    }

    int remaining = budget, total_cost = 0, total_profit = 0;

    printf("\n--- Fractional Knapsack (Greedy) ---\n");
    printf("%-20s %8s %8s %8s\n", "Project", "Cost", "Profit", "Status");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        if (fcost[i] <= remaining) {
            remaining    -= fcost[i];
            total_cost   += fcost[i];
            total_profit += fprofit[i];
            printf("%-20s %8d %8d   <- SELECTED\n", fname[i], fcost[i], fprofit[i]);
        } else {
            printf("%-20s %8d %8d   (skipped)\n", fname[i], fcost[i], fprofit[i]);
        }
    }

    printf("----------------------------------------------------\n");
    printf("%-20s %8d %8d\n", "TOTAL", total_cost, total_profit);
}

void knapsack_01() {
    int dp[MAX + 1][10001];

    for (int i = 0; i <= n; i++)
        for (int w = 0; w <= budget; w++)
            dp[i][w] = 0;

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= budget; w++) {
            dp[i][w] = dp[i-1][w];
            if (cost[i-1] <= w) {
                int take = profit[i-1] + dp[i-1][w - cost[i-1]];
                if (take > dp[i][w])
                    dp[i][w] = take;
            }
        }
    }

    int selected[MAX], count = 0, total_cost = 0;
    int w = budget;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            selected[count++] = i - 1;
            total_cost += cost[i-1];
            w -= cost[i-1];
        }
    }

    printf("\n--- 0/1 Knapsack (DP - Optimal) ---\n");
    printf("%-20s %8s %8s\n", "Project", "Cost", "Profit");
    printf("----------------------------------------------------\n");

    for (int i = count - 1; i >= 0; i--) {
        int idx = selected[i];
        printf("%-20s %8d %8d\n", name[idx], cost[idx], profit[idx]);
    }

    printf("----------------------------------------------------\n");
    printf("%-20s %8d %8d\n", "TOTAL", total_cost, dp[n][budget]);
}

int main(void) {
    printf("Enter number of projects: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nProject %d:\n", i + 1);
        printf("  Name   : "); scanf("%s", name[i]);
        printf("  Cost   : "); scanf("%d", &cost[i]);
        printf("  Profit : "); scanf("%d", &profit[i]);
    }

    printf("\nEnter total budget: ");
    scanf("%d", &budget);

    fractional_knapsack();
    knapsack_01();

    return 0;
}