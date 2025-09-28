#include <Windows.h>
#include "graph.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string filePath;
    cout << "Enter the path to the file: ";
    getline(cin, filePath);

    vector<vector<unsigned int>> graph;
    unsigned int verticesCount, edgesCount;

    if (!readGraphFromFile(filePath, graph, verticesCount, edgesCount)) {
        return 1;
    }

    printGraph(graph);

    unsigned int startVertex;
    cout << "Enter the starting vertex number: ";
    cin >> startVertex;

    if (startVertex < 1 || startVertex > verticesCount) {
        cerr << "Error: vertex number is out of range." << endl;
        return 1;
    }

    cout << "\nGraph traversal protocol:" << endl;
    dfs(static_cast<int>(startVertex), graph);

    return 0;
}
