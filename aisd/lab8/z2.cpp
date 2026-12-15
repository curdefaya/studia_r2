#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>


using namespace std;

bool hasEdge(const vector<vector<int>>& graph, int u, int v) {
    if (u < 0 || u >= graph.size() || v < 0 || v >= graph.size()) {
        return false;
    }
    return find(graph[u].begin(), graph[u].end(), v) != graph[u].end();
}

void addEdge(vector<vector<int>>& graph, int u, int v) {
    if (u < 0 || u >= graph.size() || v < 0 || v >= graph.size() || u == v) {
        return;
    }
    if (!hasEdge(graph, u, v)) {
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
}

void removeEdge(vector<vector<int>>& graph, int u, int v) {
    if (u < 0 || u >= graph.size() || v < 0 || v >= graph.size()) {
        return;
    }
    
    auto it_u = find(graph[u].begin(), graph[u].end(), v);
    if (it_u != graph[u].end()) {
        graph[u].erase(it_u);
    }

    auto it_v = find(graph[v].begin(), graph[v].end(), u);
    if (it_v != graph[v].end()) {
        graph[v].erase(it_v);
    }
}

void printGraph(const vector<vector<int>>& graph) {
    for (int i = 0; i < graph.size(); ++i) {
        cout << i << ":";
        for (int neighbor : graph[i]) {
            cout << " " << neighbor;
        }
        cout << "\n";
    }
}

// macierz sasiedztwa

bool hasEdgeMaciez(const vector<vector<int>>& matrix, int u, int v) {
    if (u < 0 || u >= matrix.size() || v < 0 || v >= matrix.size()) {
        return false;
    }
    return matrix[u][v] == 1;
}

void addEdgeMaciez(vector<vector<int>>& matrix, int u, int v) {
    if (u < 0 || u >= matrix.size() || v < 0 || v >= matrix.size() || u == v) {
        return;
    }
    matrix[u][v] = 1;
    matrix[v][u] = 1;
}

void removeEdgeMaciez(vector<vector<int>>& matrix, int u, int v) {
    if (u < 0 || u >= matrix.size() || v < 0 || v >= matrix.size()) {
        return;
    }
    matrix[u][v] = 0;
    matrix[v][u] = 0;
}

void printMaciez(const vector<vector<int>>& matrix) {
    cout << "   ";
    for (int i = 0; i < matrix.size(); ++i) {
        cout << i << " ";
    }
    cout << "\n";
    
    for (int i = 0; i < matrix.size(); ++i) {
        cout << i << "| ";
        for (int j = 0; j < matrix[i].size(); ++j) {
            cout << matrix[i][j] << " ";
        }
        cout << "\n";
    }
}

void bfsConnected(vector<vector<int>>& adj, int src, vector<bool>& visited, vector<int>& res) {
    queue<int> q;
    visited[src] = true;
    q.push(src);

    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        res.push_back(curr);

        // visit all the unvisited
        // neighbours of current node
        for (int x : adj[curr]) {
            if (!visited[x]) {
                visited[x] = true;
                q.push(x);
            }
        }
    }
}

int main() {
    int V = 5; 

    vector<vector<int>> adjList(V);
    vector<vector<int>> adjMatrix(V, vector<int>(V, 0));

    vector<pair<int, int>> edges = {
        {0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}
    };

    for (auto edge : edges) {
        addEdge(adjList, edge.first, edge.second);
        addEdgeMaciez(adjMatrix, edge.first, edge.second);
    }

    cout << "LISTA SASIEDZTWA\n";
    printGraph(adjList);

    cout << "\nMACIERZ SASIEDZTWA \n";
    printMaciez(adjMatrix);

    cout << "\nusuniecie 1-3 \n";
    cout << "sprawdzanie usuniecia 1-3 przed" 
         << (hasEdge(adjList, 1, 3) ? "TAK" : "NIE") << "\n";

    removeEdge(adjList, 1, 3);
    removeEdgeMaciez(adjMatrix, 1, 3);

    cout << "sprawdzanie usuniecia 1-3" 
         << (hasEdgeMaciez(adjMatrix, 1, 3) ? "TAK" : "NIE") << "\n";

    return 0;
}
