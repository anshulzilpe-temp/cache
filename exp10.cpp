#include <iostream>
#include <vector>
#include <set>

using namespace std;

void vertexCoverApprox(int V, int E, vector<pair<int, int>>& edges) {
    set<int> cover;
    vector<bool> visitedEdge(E, false);
    
    for (int i = 0; i < E; i++) {
        if (!visitedEdge[i]) {
            int u = edges[i].first;
            int v = edges[i].second;
            
            cover.insert(u);
            cover.insert(v);

            for (int j = i; j < E; j++) {
                if (!visitedEdge[j]) {
                    if (edges[j].first == u || edges[j].first == v || 
                        edges[j].second == u || edges[j].second == v) {
                        visitedEdge[j] = true;
                    }
                }
            }
        }
    }
    
    cout << "\nApproximate Vertex Cover Size: " << cover.size() << "\n";
    cout << "Vertices in the cover: ";
    for (int v : cover) {
        cout << v << " ";
    }
    cout << "\n";
}

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;
    
    vector<pair<int, int>> edges(E);
    cout << "Enter the edges as pairs of vertices (e.g., 0 1):\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].first >> edges[i].second;
    }
    
    vertexCoverApprox(V, E, edges);
    
    return 0;
}