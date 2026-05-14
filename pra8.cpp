// #include <iostream>
// using namespace std;

// int knapsack(int W, int wt[], int val[], int n) {
//     int dp[n+1][W+1];

//     for(int i = 0; i <= n; i++) {
//         for(int w = 0; w <= W; w++) {
//             if(i == 0 || w == 0)
//                 dp[i][w] = 0;
//             else if(wt[i-1] <= w)
//                 dp[i][w] = max(val[i-1] + dp[i-1][w-wt[i-1]], dp[i-1][w]);
//             else
//                 dp[i][w] = dp[i-1][w];
//         }
//     }
//     return dp[n][W];
// }

// int main() {
//     int val[] = {60, 100, 120};
//     int wt[] = {10, 20, 30};
//     int W = 50;
//     int n = 3;

//     cout << "Maximum value = " << knapsack(W, wt, val, n);

//     return 0;
// }

#include <iostream>
#include <climits>
using namespace std;

int matrixChain(int arr[], int n) {
    int dp[n][n];

    for(int i = 1; i < n; i++)
        dp[i][i] = 0;

    for(int len = 2; len < n; len++) {
        for(int i = 1; i < n - len + 1; i++) {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;

            for(int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k+1][j] + arr[i-1]*arr[k]*arr[j];

                if(cost < dp[i][j])
                    dp[i][j] = cost;
            }
        }
    }
    return dp[1][n-1];
}

int main() {
    int arr[] = {1, 2, 3, 4};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Minimum number of multiplications = " << matrixChain(arr, n);

    return 0;
}