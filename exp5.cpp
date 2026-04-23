#include <iostream>

using namespace std;

#define V 5

void printCycle(int path[]) {
    for (int i = 0; i < V; i++) {
        cout << path[i] << " - ";
    }
    cout << path[0] << endl;
}

bool isSafe(int v, bool graph[V][V], int path[], int pos) {
    if (graph[path[pos - 1]][v] == 0) {
        return false;
    }

    for (int i = 0; i < pos; i++) {
        if (path[i] == v) {
            return false;
        }
    }

    return true;
}

void solveHamiltonian(bool graph[V][V], int path[], int pos, bool &found) {
    if (pos == V) {
        if (graph[path[pos - 1]][path[0]] == 1) {
            printCycle(path);
            found = true;
        }
        return; 
    }

    for (int v = 1; v < V; v++) {
        if (isSafe(v, graph, path, pos)) {
            path[pos] = v;
            solveHamiltonian(graph, path, pos + 1, found);
            path[pos] = -1;
        }
    }
}

void findHamiltonianCycles(bool graph[V][V]) {
    int path[V];
    
    for (int i = 0; i < V; i++) {
        path[i] = -1;
    }

    path[0] = 0;
    bool found = false;

    solveHamiltonian(graph, path, 1, found);

    if (!found) {
        cout << "No Hamiltonian Cycle exists in this graph." << endl;
    }
}

int main() {
    bool graph[V][V] = {
        {0, 1, 0, 1, 0},
        {1, 0, 1, 1, 1},
        {0, 1, 0, 0, 1},
        {1, 1, 0, 0, 1},
        {0, 1, 1, 1, 0},
    };

    cout << "All Hamiltonian Cycles starting from vertex 0:\n";
    findHamiltonianCycles(graph);

    return 0;
}