#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int INF = 1e9;

int bfs(vector<vector<int>>& rGraph, int s, int t, vector<int>& parent) 
{
    int n = rGraph.size();
    fill(parent.begin(), parent.end(), -1);
    queue<pair<int, int>> q;
    q.push({s, INF});
    parent[s] = s;

    while (!q.empty()) {
        int u = q.front().first, flow = q.front().second;
        q.pop();
        for (int v = 0; v < n; ++v) {
            if (parent[v] == -1 && rGraph[u][v] > 0) {
                parent[v] = u;
                int new_flow = min(flow, rGraph[u][v]);
                if (v == t) return new_flow;
                q.push({v, new_flow});
            }
        }
    }
    return 0;
}

int edmondsKarp(vector<vector<int>>& capacity, int s, int t) 
{
    int flow = 0;
    int n = capacity.size();
    vector<vector<int>> rGraph = capacity;
    vector<int> parent(n);

    while (int new_flow = bfs(rGraph, s, t, parent)) 
	{
        flow += new_flow;
        int cur = t;
        while (cur != s) {
            int prev = parent[cur];
            rGraph[prev][cur] -= new_flow;
            rGraph[cur][prev] += new_flow;
            cur = prev;
        }
    }
    return flow;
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

    int maxFlow = edmondsKarp(capacity, s, t);
    cout << "Maximum Flow: " << maxFlow << endl;
    return 0;
}
