#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

const int INF = 1e9;

bool dfs(int u, int t, vector<vector<int>>& rGraph, vector<bool>& visited, vector<int>& parent) {
    visited[u] = true;
    if (u == t) return true;
    for (int v = 0; v < rGraph.size(); ++v) {
        if (!visited[v] && rGraph[u][v] > 0) {
            parent[v] = u;
            if (dfs(v, t, rGraph, visited, parent))
                return true;
        }
    }
    return false;
}

int fordFulkerson(vector<vector<int>>& capacity, int s, int t) 
{
    int n = capacity.size();
    vector<vector<int>> rGraph = capacity;
    vector<int> parent(n);
    int maxFlow = 0;

    while (true) {
        vector<bool> visited(n, false);
        fill(parent.begin(), parent.end(), -1);
        if (!dfs(s, t, rGraph, visited, parent)) break;

        int flow = INT_MAX;
        for (int v = t; v != s; v = parent[v])
            flow = min(flow, rGraph[parent[v]][v]);

        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            rGraph[u][v] -= flow;
            rGraph[v][u] += flow;
        }

        maxFlow += flow;
    }
    return maxFlow;
}

int main() 
{
    int n = 6, s = 0, t = 5;
    vector<vector<int>> capacity = 
	{
        {0, 16, 13, 0, 0, 0},
        {0, 0, 10, 12, 0, 0},
        {0, 4, 0, 0, 14, 0},
        {0, 0, 9, 0, 0, 20},
        {0, 0, 0, 7, 0, 4},
        {0, 0, 0, 0, 0, 0}
    };

    int maxFlow = fordFulkerson(capacity, s, t);
    cout << "Maximum Flow: " << maxFlow << endl;
    return 0;
}
