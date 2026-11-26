#include <iostream>
using namespace std;

const int N = 4;
const int INF = 999;
char router[N] = {'A', 'B', 'C', 'D'};

void dijkstra(int graph[N][N], int source) {
    int dist[N], visited[N] = {0}, parent[N];

    // Set all distances to infinity and parents to -1.
    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[source] = 0;

    // Select the nearest unvisited router and update its neighbours.
    for (int count = 0; count < N - 1; count++) {
        int minDist = INF, u = -1;

        for (int i = 0; i < N; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (int v = 0; v < N; v++) {
            if (!visited[v] && graph[u][v] != INF &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Display cost and the first router (next hop) on each shortest path.
    cout << "\nRouting Table for Router " << router[source] << endl;
    cout << "Destination\tCost\tNext Hop\n";

    for (int i = 0; i < N; i++) {
        cout << router[i] << "\t\t";

        if (dist[i] == INF) {
            cout << "INF\tNone";
        } else {
            cout << dist[i] << "\t";
            if (i == source) {
                cout << "-";
            } else {
                int current = i;
                while (parent[current] != source && parent[current] != -1)
                    current = parent[current];
                cout << router[current];
            }
        }
        cout << endl;
    }
}

int main() {
    int graph[N][N] = {
        {0,   2,   8,   INF},
        {2,   0,   3,   7},
        {8,   3,   0,   1},
        {INF, 7,   1,   0}
    };

    cout << "LINK STATE ROUTING\n";
    for (int i = 0; i < N; i++)
        dijkstra(graph, i);

    return 0;
}
