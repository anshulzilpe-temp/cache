#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9; // Represents infinity

void floydWarshall(int V, vector<vector<int>>& graph) {
    vector<vector<int>> dist = graph;
    
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
    
    cout << "\nShortest Distance Matrix:\n";
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (dist[i][j] == INF) cout << "INF\t";
            else cout << dist[i][j] << "\t";
        }
        cout << "\n";
    }
}

int main() {
    int V;
    cout << "Enter the number of vertices: ";
    cin >> V;
    
    vector<vector<int>> graph(V, vector<int>(V));
    cout << "Enter the adjacency matrix (type 99999 for INF):\n";
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            cin >> graph[i][j];
            if (graph[i][j] == 99999) graph[i][j] = INF;
        }
    }
    
    floydWarshall(V, graph);
    return 0;
}