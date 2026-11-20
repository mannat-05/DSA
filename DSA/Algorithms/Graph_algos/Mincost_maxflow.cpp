#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev, cap, cost;
};

const int INF = 1e9;
vector<vector<Edge>> g;
vector<int> dist, potential, parentV, parentE;

void addEdge(int u, int v, int cap, int cost) {
    g[u].push_back({v, (int)g[v].size(), cap, cost});
    g[v].push_back({u, (int)g[u].size() - 1, 0, -cost});
}

bool dijkstra(int s, int t, int n) {
    dist.assign(n, INF);
    parentV.assign(n, -1);
    parentE.assign(n, -1);
    dist[s] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, s});

    while (!pq.empty()) 
	{
        pair<int, int> top = pq.top(); pq.pop();
		int d = top.first;
		int u = top.second;
        if (d > dist[u]) continue;
        for (int i = 0; i < g[u].size(); ++i) {
            Edge &e = g[u][i];
            int v = e.to;
            int cost = e.cost + potential[u] - potential[v];
            if (e.cap > 0 && dist[v] > dist[u] + cost) {
                dist[v] = dist[u] + cost;
                parentV[v] = u;
                parentE[v] = i;
                pq.push({dist[v], v});
            }
        }
    }
    return dist[t] != INF;
}

pair<int, int> minCostMaxFlow(int s, int t, int n) {
    int flow = 0, cost = 0;
    potential.assign(n, 0);

    while (dijkstra(s, t, n)) {
        for (int i = 0; i < n; ++i)
            if (dist[i] < INF) potential[i] += dist[i];

        int f = INF;
        for (int v = t; v != s; v = parentV[v])
            f = min(f, g[parentV[v]][parentE[v]].cap);

        flow += f;
        cost += f * potential[t];
        for (int v = t; v != s; v = parentV[v]) {
            Edge &e = g[parentV[v]][parentE[v]];
            e.cap -= f;
            g[v][e.rev].cap += f;
        }
    }
    return {flow, cost};
}

int main() 
{
    int n = 4, s = 0, t = 3;
    g.assign(n, vector<Edge>());

    addEdge(0, 1, 3, 1);
    addEdge(0, 2, 2, 2);
    addEdge(1, 3, 2, 3);
    addEdge(2, 1, 1, 1);
    addEdge(2, 3, 3, 1);

    pair<int, int> result = minCostMaxFlow(s, t, n);
	int flow = result.first;
	int cost = result.second;
    cout << "Max Flow: " << flow << ", Min Cost: " << cost << endl;
    return 0;
}
