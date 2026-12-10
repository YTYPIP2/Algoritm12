#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>
using namespace std;

const int INF = 1000000000;
using Matrix = vector<vector<int>>;

vector<int> dijkstra(const Matrix& graph, int source) {
    int n = static_cast<int>(graph.size());
    vector<int> distance(n, INF);
    vector<bool> used(n);
    distance[source] = 0;
    for (int step = 0; step < n; ++step) {
        // ближайшая непосещённая вершина
        int best = -1;
        for (int i = 0; i < n; ++i)
            if (!used[i] && (best == -1 || distance[i] < distance[best]))
                best = i;
        if (best == -1 || distance[best] == INF)
            break;
        used[best] = true;
        for (int i = 0; i < n; ++i)
            if (graph[best][i] < INF)
                distance[i] = min(distance[i], distance[best] + graph[best][i]);
    }
    return distance;
}

Matrix floyd(Matrix distance) {
    int n = static_cast<int>(distance.size());
    // добавляем промежуточную вершину
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (distance[i][k] < INF && distance[k][j] < INF)
                    distance[i][j] = min(distance[i][j], distance[i][k] + distance[k][j]);
    return distance;
}

int diameter(const Matrix& distance) {
    int answer = 0;
    for (const auto& row : distance)
        for (int d : row) {
            if (d == INF)
                return INF;
            answer = max(answer, d);
        }
    return answer;
}

Matrix sparseGraph(int n, mt19937& random) {
    Matrix graph(n, vector<int>(n, INF));
    for (int i = 0; i < n; ++i) {
        graph[i][i] = 0;
        if (i > 0)
            graph[i][i - 1] = graph[i - 1][i] = 1 + static_cast<int>(random() % 20);
    }
    for (int i = 0; i < n; ++i) {
        int j = static_cast<int>(random() % n);
        if (i != j && graph[i][j] == INF)
            graph[i][j] = graph[j][i] = 1 + static_cast<int>(random() % 20);
    }
    return graph;
}

int main() {
    Matrix example = {{0, 2, INF, 15}, {2, 0, 3, INF}, {INF, 3, 0, 4}, {15, INF, 4, 0}};
    const auto distances = floyd(example);
    cout << "From 0:";
    for (int x : dijkstra(example, 0))
        cout << ' ' << x;
    cout << "\nDiameter: " << diameter(distances) << "\nSize Source Dijkstra Floyd Equal\n";

    mt19937 random(7);
    for (int n : {10, 20, 50, 100}) {
        auto graph = sparseGraph(n, random);
        int source = static_cast<int>(random() % n);
        auto start = chrono::steady_clock::now();
        auto first = dijkstra(graph, source);
        auto mid = chrono::steady_clock::now();
        auto second = floyd(graph);
        auto end = chrono::steady_clock::now();
        if (first != second[source])
            return 1;
        cout << n << ' ' << source << ' '
             << chrono::duration_cast<chrono::microseconds>(mid - start).count() << "us "
             << chrono::duration_cast<chrono::microseconds>(end - mid).count() << "us 1\n";
    }
}
