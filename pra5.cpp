#include <iostream>
using namespace std;

int main() {
    int amount;
    int coins[] = {2000, 500, 200, 100, 50, 20, 10, 5, 2, 1};
    int n = 10;

    cout << "Enter amount: ";
    cin >> amount;

    cout << "Coins used:\n";
    for (int i = 0; i < n; i++) {
        if (amount >= coins[i]) {
            int count = amount / coins[i];
            amount = amount % coins[i];
            cout << coins[i] << " x " << count << endl;
        }
    }
    return 0;
}

#include <iostream>
using namespace std;

int main() {
    int n;
    float capacity;

    cout << "Enter number of items: ";
    cin >> n;

    float profit[n], weight[n], ratio[n];
    for (int i = 0; i < n; i++) {
        cout << "Enter profit and weight of item " << i + 1 << ": ";
        cin >> profit[i] >> weight[i];
        ratio[i] = profit[i] / weight[i];
    }

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    // Sorting items by profit/weight ratio (descending)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ratio[i] < ratio[j]) {
                swap(ratio[i], ratio[j]);
                swap(profit[i], profit[j]);
                swap(weight[i], weight[j]);
            }
        }
    }

    float totalProfit = 0.0;
    for (int i = 0; i < n; i++) {
        if (weight[i] <= capacity) {
            totalProfit += profit[i];
            capacity -= weight[i];
        } else {
            totalProfit += ratio[i] * capacity;
            break;
        }
    }

    cout << "Maximum profit: " << totalProfit << endl;
    return 0;
}

