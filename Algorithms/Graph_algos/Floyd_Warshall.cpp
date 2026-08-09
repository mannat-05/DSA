#include <iostream>
#include <vector>
using namespace std;

const int INF = 1e9;

void floydWarshall(int n, vector<vector<int>>& dist) 
{
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    // Check for negative cycles
    for (int i = 0; i < n; ++i)
        if (dist[i][i] < 0) 
		{
            cout << "Negative-weight cycle detected\n";
            return;
        }

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cout << "dist[" << i << "][" << j << "] = " << dist[i][j] << "\n";
}

int main() 
{
    const int INF = 1e9;
    int n = 4;
    vector<vector<int>> dist = {
        {0, 3, INF, 5},
        {2, 0, INF, 4},
        {INF, 1, 0, INF},
        {INF, INF, 2, 0}
    };
    floydWarshall(n, dist);
    return 0;
}
