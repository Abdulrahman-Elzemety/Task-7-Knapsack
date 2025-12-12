#include <iostream>
#include <algorithm>
using namespace std;

struct Item {
    string name;
    int price;
};


Item* greedyKnapsack(Item* items, int n, int budget, int& count) {

    Item* sorted = new Item[n];
    for (int i = 0; i < n; i++) sorted[i] = items[i];

    sort(sorted, sorted + n, [](const Item& a, const Item& b) {
        return a.price < b.price;
        });

    Item* selected = new Item[n];
    count = 0;
    int total = 0;

    for (int i = 0; i < n; i++) {
        if (total + sorted[i].price <= budget) {
            selected[count++] = sorted[i];
            total += sorted[i].price;
        }
    }

    delete[] sorted;
    return selected;
}


Item* dpKnapsack(Item* items, int n, int budget, int& count) {

    int** dp = new int* [n + 1];
    for (int i = 0; i <= n; i++) {
        dp[i] = new int[budget + 1]();
    }

    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= budget; w++) {
            if (items[i - 1].price <= w) {
                dp[i][w] = max(
                    items[i - 1].price + dp[i - 1][w - items[i - 1].price],
                    dp[i - 1][w]
                );
            }
            else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    Item* selected = new Item[n];
    count = 0;
    int w = budget;

    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            selected[count++] = items[i - 1];
            w -= items[i - 1].price;
        }
    }

    for (int i = 0; i <= n; i++) delete[] dp[i];
    delete[] dp;

    return selected;
}


int main() {
        int budget, n;

        cout << "Enter budget: ";
        cin >> budget;

        cout << "Enter number of items: ";
        cin >> n;

        Item* items = new Item[n];

        cout << "\nEnter items:- \n";
        for (int i = 0; i < n; i++) {
            cout << "Item " << i + 1 << " name: ";
            cin >> items[i].name;

            cout << "Item " << i + 1 << " price: ";
            cin >> items[i].price;
        }


    cout << "\nGreedy Result: \n";
    int gCount = 0;
    Item* g = greedyKnapsack(items, n, budget, gCount);

    int gTotal = 0;
    for (int i = 0; i < gCount; i++) {
        cout << g[i].name << " - $" << g[i].price << endl;
        gTotal += g[i].price;
    }
    cout << "Total: $" << gTotal << "\n\n";

    cout << "DP Result: \n";
    int dCount = 0;
    Item* d = dpKnapsack(items, n, budget, dCount);

    int dTotal = 0;
    for (int i = 0; i < dCount; i++) {
        cout << d[i].name << " - $" << d[i].price << endl;
        dTotal += d[i].price;
    }
    cout << "Total: $" << dTotal << "\n\n";


    delete[] items;
    delete[] g;
    delete[] d;
}
