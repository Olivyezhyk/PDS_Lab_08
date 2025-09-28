#include "Graph.h"

bool readGraphFromFile(const string& filePath, vector<vector<unsigned int>>& graph, unsigned int& verticesCount, unsigned int& edgesCount) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Failed to open file. Check the path." << endl;
        return false;
    }

    if (!(file >> verticesCount >> edgesCount)) {
        cerr << "Failed to read number of vertices and edges." << endl;
        return false;
    }

    graph.resize(verticesCount);

    for (unsigned int i = 0; i < edgesCount; ++i) {
        unsigned int u, v;
        if (!(file >> u >> v)) {
            cerr << "Error reading edge." << endl;
            return false;
        }
        graph[u - 1].push_back(v - 1);
        graph[v - 1].push_back(u - 1);

    }
    file.close();
    return true;
}

void printGraph(const vector<vector<unsigned int>>& graph) {
    cout << "Adjacency list of the graph:" << endl;
    for (unsigned int i = 0; i < graph.size(); ++i) {
        cout << i + 1 << ": ";
        for (unsigned int neighbor : graph[i]) {
            cout << neighbor + 1 << " ";
        }
        cout << endl;
    }
}

void printStack(const stack<int>& s) {
    stack<int> temp = s;
    cout << "[";
    bool first = true;
    while (!temp.empty()) {
        if (!first) cout << ", ";
        cout << temp.top() + 1;
        temp.pop();
        first = false;
    }
    cout << "]";
}

void dfs(int start, const vector<vector<unsigned int>>& adjList) {
    vector<bool> visited(adjList.size(), false);
    vector<int> dfsNumber(adjList.size(), -1);
    stack<int> s;
    int dfsCount = 0;

    s.push(start);

    cout << setw(20) << "Current vertex"
        << setw(20) << "DFS number"
        << setw(20) << "Stack" << endl;

    while (!s.empty()) {
        int current = s.top();
        s.pop();

        if (!visited[current]) {
            visited[current] = true;
            dfsNumber[current] = ++dfsCount;

            cout << setw(20) << current + 1
                << setw(20) << dfsNumber[current]
                << setw(20);

            stack<int> tempStack = s;
            tempStack.push(current);
            printStack(tempStack);
            cout << endl;

            for (auto it = adjList[current].rbegin(); it != adjList[current].rend(); ++it) {
                if (!visited[*it]) {
                    s.push(*it);
                }
            }
        }
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string filePath;
    cout << "Enter file path: ";
    getline(cin, filePath);

    vector<vector<unsigned int>> graph;
    unsigned int verticesCount, edgesCount;

    if (!readGraphFromFile(filePath, graph, verticesCount, edgesCount)) {
        return 1;
    }

    printGraph(graph);

    unsigned int startVertex;
    cout << "Enter starting vertex number: ";
    cin >> startVertex;

    if (startVertex < 1 || startVertex > verticesCount) {
        cerr << "Error: vertex number out of range." << endl;
        return 1;
    }

    cout << "DFS traversal protocol:" << endl;
    dfs(startVertex - 1, graph);

    return 0;
}
