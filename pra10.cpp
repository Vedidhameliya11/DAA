#include <iostream>
#include <queue>
#include <vector>
#include <climits>
using namespace std;

#define N 4

struct Node {
    vector<int> path;
    int cost;
    int bound;
    int level;
};

int costMatrix[N][N] = {
    {9, 2, 7, 8},
    {6, 4, 3, 7},
    {5, 8, 1, 8},
    {7, 6, 9, 4}
};

int calculateBound(Node node) {
    int bound = node.cost;
    vector<bool> assigned(N, false);

    for (int i = 0; i < node.path.size(); i++)
        assigned[node.path[i]] = true;

    for (int i = node.level + 1; i < N; i++) {
        int minCost = INT_MAX;
        for (int j = 0; j < N; j++) {
            if (!assigned[j] && costMatrix[i][j] < minCost)
                minCost = costMatrix[i][j];
        }
        bound += minCost;
    }

    return bound;
}

struct Compare {
    bool operator()(Node a, Node b) {
        return a.bound > b.bound;
    }
};

int branchAndBound() {
    priority_queue<Node, vector<Node>, Compare> pq;

    Node root;
    root.path = {};
    root.cost = 0;
    root.level = -1;
    root.bound = calculateBound(root);

    pq.push(root);

    int minCost = INT_MAX;

    while (!pq.empty()) {
        Node node = pq.top();
        pq.pop();

        if (node.bound >= minCost)
            continue;

        if (node.level == N - 1) {
            minCost = node.cost;
            continue;
        }

        int nextLevel = node.level + 1;

        for (int j = 0; j < N; j++) {
            bool assigned = false;

            for (int k = 0; k < node.path.size(); k++) {
                if (node.path[k] == j) {
                    assigned = true;
                    break;
                }
            }

            if (!assigned) {
                Node child;
                child.path = node.path;
                child.path.push_back(j);
                child.level = nextLevel;
                child.cost = node.cost + costMatrix[nextLevel][j];
                child.bound = calculateBound(child);

                if (child.bound < minCost)
                    pq.push(child);
            }
        }
    }

    return minCost;
}

int main() {
    cout << "Minimum cost: " << branchAndBound();
    return 0;
}