// #include <iostream>
// using namespace std;

// #define V 5

// int minKey(int key[], bool mstSet[]) {
//     int min = INT_MAX, min_index;

//     for (int v = 0; v < V; v++)
//         if (mstSet[v] == false && key[v] < min)
//             min = key[v], min_index = v;

//     return min_index;
// }

// void printMST(int parent[], int graph[V][V]) {
//     cout << "Edge \tWeight\n";
//     for (int i = 1; i < V; i++)
//         cout << parent[i] << " - " << i << " \t" << graph[i][parent[i]] << endl;
// }

// void primMST(int graph[V][V]) {
//     int parent[V];
//     int key[V];
//     bool mstSet[V];

//     for (int i = 0; i < V; i++) {
//         key[i] = INT_MAX;
//         mstSet[i] = false;
//     }

//     key[0] = 0;
//     parent[0] = -1;

//     for (int count = 0; count < V - 1; count++) {
//         int u = minKey(key, mstSet);
//         mstSet[u] = true;

//         for (int v = 0; v < V; v++)
//             if (graph[u][v] && mstSet[v] == false && graph[u][v] < key[v]) {
//                 parent[v] = u;
//                 key[v] = graph[u][v];
//             }
//     }

//     printMST(parent, graph);
// }

// int main() {
//     int graph[V][V] = {
//         {0, 2, 0, 6, 0},
//         {2, 0, 3, 8, 5},
//         {0, 3, 0, 0, 7},
//         {6, 8, 0, 0, 9},
//         {0, 5, 7, 9, 0}
//     };

//     primMST(graph);
//     return 0;
// }

#include <iostream>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, weight;
};

bool compare(Edge a, Edge b) {
    return a.weight < b.weight;
}

int findParent(int parent[], int i) {
    if (parent[i] == i)
        return i;
    return findParent(parent, parent[i]);
}

void unionSet(int parent[], int x, int y) {
    int xset = findParent(parent, x);
    int yset = findParent(parent, y);
    parent[xset] = yset;
}

void kruskal(Edge edges[], int V, int E) {
    sort(edges, edges + E, compare);

    int parent[V];
    for (int i = 0; i < V; i++)
        parent[i] = i;

    cout << "Edge \tWeight\n";

    int count = 0;
    for (int i = 0; i < E && count < V - 1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        int setU = findParent(parent, u);
        int setV = findParent(parent, v);

        if (setU != setV) {
            cout << u << " - " << v << " \t" << edges[i].weight << endl;
            unionSet(parent, setU, setV);
            count++;
        }
    }
}

int main() {
    int V = 4;
    int E = 5;

    Edge edges[E] = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };

    kruskal(edges, V, E);
    return 0;
}