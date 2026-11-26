#include <iostream>
using namespace std;

const int N = 4;
const int INF = 999;

int main() {
    char router[N] = {'A', 'B', 'C', 'D'};

    int cost[N][N] = {
        {0,   2,   8,   INF},
        {2,   0,   3,   7},
        {8,   3,   0,   1},
        {INF, 7,   1,   0}
    };

    int dist[N][N], nextHop[N][N];

    // Initially, each router knows only its direct link costs.
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            dist[i][j] = cost[i][j];
            if (i != j && cost[i][j] != INF)
                nextHop[i][j] = j;
            else
                nextHop[i][j] = -1;
        }
    }

    // Exchange distance information until no route changes.
    bool updated;
    do {
        updated = false;
        int newDist[N][N];
        int newNextHop[N][N];

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                newDist[i][j] = dist[i][j];
                newNextHop[i][j] = nextHop[i][j];
            }
        }

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                for (int k = 0; k < N; k++) {
                    if (cost[i][k] != INF && dist[k][j] != INF) {
                        int newCost = cost[i][k] + dist[k][j];
                        if (newCost < newDist[i][j]) {
                            newDist[i][j] = newCost;
                            newNextHop[i][j] = k;
                            updated = true;
                        }
                    }
                }
            }
        }

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                dist[i][j] = newDist[i][j];
                nextHop[i][j] = newNextHop[i][j];
            }
        }
    } while (updated);

    // Display each router's final routing table.
    for (int i = 0; i < N; i++) {
        cout << "\nRouting Table for Router " << router[i] << endl;
        cout << "Destination\tCost\tNext Hop\n";

        for (int j = 0; j < N; j++) {
            cout << router[j] << "\t\t";
            if (dist[i][j] == INF)
                cout << "INF\t";
            else
                cout << dist[i][j] << "\t";

            if (i == j)
                cout << "-";
            else if (nextHop[i][j] == -1)
                cout << "None";
            else
                cout << router[nextHop[i][j]];

            cout << endl;
        }
    }

    return 0;
}
