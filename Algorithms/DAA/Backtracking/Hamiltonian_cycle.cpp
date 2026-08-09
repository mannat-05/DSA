#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int V = 6;
vector<vector<int>> graph(V + 1);
vector<int> path(V, -1);
vector<bool> visited(V + 1, false);

bool isSafe(int v, int pos) 
{
    if (!visited[v]) 
	{
        if (pos == 0 || find(graph[path[pos - 1]].begin(), graph[path[pos - 1]].end(), v) != graph[path[pos - 1]].end())
            return true;
    }
    return false;
}

bool hamiltonian(int pos) 
{
    if (pos == V) 
	{
        return find(graph[path[pos - 1]].begin(), graph[path[pos - 1]].end(), path[0]) != graph[path[pos - 1]].end();
    }
    for (int v = 2; v <= V; ++v) 
	{
        if (isSafe(v, pos)) 
		{
            path[pos] = v;
            visited[v] = true;
            if (hamiltonian(pos + 1)) return true;
            visited[v] = false;
        }
    }
    return false;
}

int main() {
    vector<pair<int, int>> edges = {
        {1,2},{2,3},{3,4},{4,5},{5,6},{6,1},{1,3},{2,5}
    };
    for (const pair<int, int>& edge : edges) {
	    int u = edge.first;
	    int v = edge.second;
	    graph[u].push_back(v);
	    graph[v].push_back(u);
	}
    path[0] = 1;
    visited[1] = true;
    if (hamiltonian(1)) 
	{
        cout << "Hamiltonian Cycle: ";
        for (int v : path) cout << v << " ";
        cout << path[0] << endl;
    } 
	else 
	{
        cout << "None\n";
    }
    return 0;
}
