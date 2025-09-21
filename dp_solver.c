#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include<math.h>

// Fibonacci Sequence
int fibonacci(int n) {
    if(n <=1){
        return n;
    } 
    return fibonacci(n-1)+fibonacci(n-2);
}

// 0/1 Knapsack Problem
int knapsack(int W, int weights[], int values[], int n) {
    int K[n + 1][W + 1];

    // Build the K[][] table in a bottom-up manner
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0) {
                K[i][w] = 0; // Base case: no item or no capacity
            } else if (weights[i - 1] <= w) {
                K[i][w] = fmax(values[i - 1] + K[i - 1][w - weights[i - 1]], K[i - 1][w]);
            } else {
                K[i][w] = K[i - 1][w]; // Can't include this item
            }
        }
    }

    return K[n][W]; // The result is in the bottom-right corner
}


// Longest Common Subsequence
int lcs(char *X, char *Y, int m, int n) {
    int L[m+1][n+1];
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                L[i][j] = 0;
            } else if (X[i - 1] == Y[j - 1]) {
                L[i][j] = L[i - 1][j - 1] + 1;
            } else {
                L[i][j] = (L[i - 1][j] > L[i][j - 1]) ? L[i - 1][j] : L[i][j - 1];
            }
        }
    }
    return L[m][n];
}
// Edit Distance
int editDistance(char *str1, char *str2, int m, int n) {
    int dp[m + 1][n + 1];

    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0) {
                dp[i][j] = j; // If first string is empty
            } else if (j == 0) {
                dp[i][j] = i; // If second string is empty
            } else if (str1[i - 1] == str2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + fmin(fmin(dp[i - 1][j], dp[i][j - 1]), dp[i - 1][j - 1]);
            }
        }
    }
    return dp[m][n];
}

// Coin Change Problem
int coinChange(int coins[], int m, int n) {
    int dp[n + 1];
    memset(dp, 0, sizeof(dp));
    dp[0] = 1;

    for (int i = 0; i < m; i++) {
        for (int j = coins[i]; j <= n; j++) {
            dp[j] += dp[j - coins[i]];
        }
    }
    return dp[n];
}

// Matrix Chain Multiplication
int matrixChainMultiplication(int p[], int n) {
    int m[n][n];
    for (int i = 1; i < n; i++) {
        m[i][i] = 0;
    }

    for (int len = 2; len < n; len++) {
        for (int i = 1; i < n - len + 1; i++) {
            int j = i + len - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (q < m[i][j]) {
                    m[i][j] = q;
                }
            }
        }
    }
    return m[1][n - 1];
}

// Subset Sum Problem
int subsetSum(int set[], int n, int sum) {
    int dp[n + 1][sum + 1];

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= sum; j++) {
            if (j == 0) {
                dp[i][j] = 1; // Sum of 0 can always be achieved
            } else if (i == 0) {
                dp[i][j] = 0; // Sum cannot be achieved with 0 items
            } else if (set[i - 1] <= j) {
                dp[i][j] = dp[i - 1][j] || dp[i - 1][j - set[i - 1]];
            } else {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }
    return dp[n][sum];
}

// Longest Increasing Subsequence
int lis(int arr[], int n) {
    int lis[n];
    memset(lis, 0, sizeof(lis));

    for (int i = 0; i < n; i++) {
        lis[i] = 1; // Initialize LIS values for all indexes
    }

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[i] > arr[j] && lis[i] < lis[j] + 1) {
                lis[i] = lis[j] + 1;
            }
        }
    }

    int maximum = 0;
    for (int i = 0; i < n; i++) {
        maximum = fmax(maximum, lis[i]);
    }
    return maximum;
}
// Main function to handle different problems
int main(int argc, char *argv[]) {
    if (strcmp(argv[1], "fibonacci") == 0) {
        int n = atoi(argv[2]);
        
        printf("%d\n", fibonacci(n));
    }else if (strcmp(argv[1], "knapsack") == 0) {
        int weights[100], values[100], weight_count = 0;
        char *weight_token = strtok(argv[2], ",");
        while (weight_token != NULL) {
            weights[weight_count++] = atoi(weight_token);
            weight_token = strtok(NULL, ",");
        }

        char *value_token = strtok(argv[3], ",");
        int value_count = 0;
        while (value_token != NULL) {
            values[value_count++] = atoi(value_token);
            value_token = strtok(NULL, ",");
        }

        int capacity = atoi(argv[4]);
        printf("Maximum value in knapsack: %d\n", knapsack(capacity, weights, values, weight_count));
    } else if (strcmp(argv[1], "lcs") == 0) {
        printf("%d\n", lcs(argv[2], argv[3], strlen(argv[2]), strlen(argv[3])));
    }else if (strcmp(argv[1], "editDistance") == 0) {
        printf("%d\n", editDistance(argv[2], argv[3], strlen(argv[2]), strlen(argv[3])));
    } else if (strcmp(argv[1], "coinChange") == 0) {
        int coins[100], amount;
        int coinCount = 0;

        // Parse coins
        char *token = strtok(argv[2], ",");
        while (token != NULL) {
            coins[coinCount++] = atoi(token);
            token = strtok(NULL, ",");
        }

        amount = atoi(argv[3]);
        printf("%d\n", coinChange(coins, coinCount, amount));
    } else if (strcmp(argv[1], "matrixChain") == 0) {
        int p[100], n;
        char *token = strtok(argv[2], ",");
        n = 0;

        // Parse dimensions
        while (token != NULL) {
            p[n++] = atoi(token);
            token = strtok(NULL, ",");
        }

        printf("%d\n", matrixChainMultiplication(p, n));
    } else if (strcmp(argv[1], "subsetSum") == 0) {
        int set[100], sum;
        int setCount = 0;

        // Parse set
        char *token = strtok(argv[2], ",");
        while (token != NULL) {
            set[setCount++] = atoi(token);
            token = strtok(NULL, ",");
        }

        sum = atoi(argv[3]);
        printf("%d\n", subsetSum(set, setCount, sum));
    } else if (strcmp(argv[1], "lis") == 0) {
        int arr[100], n;
        char *token = strtok(argv[2], ",");
        n = 0;

        // Parse array
        while (token != NULL) {
            arr[n++] = atoi(token);
            token = strtok(NULL, ",");
        }

        printf("%d\n", lis(arr, n));
    } else {
        printf("Unknown problem type.\n");
    }
    return 0;
}
