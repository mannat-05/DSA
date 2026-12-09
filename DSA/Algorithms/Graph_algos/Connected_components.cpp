#include <bits/stdc++.h>
using namespace std;

int main() 
{
    vector<vector<int>> graph = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}}; // edge list
    int n = 7;

    vector<vector<int>> adj(n); // adjacency list
    for (const auto& edge : graph) 
    {
        adj[edge[0]].push_back(edge[1]);
        adj[edge[1]].push_back(edge[0]); // undirected graph
    }

    vector<bool> visited(n, false);
    vector<vector<int>> components;
    for (int i=0; i<n; i++) 
    {
        if (visited[i]) continue;
        vector<int> comp;
        stack<int> s;
        s.push(i);
        while (!s.empty()) 
        {
            int node = s.top();
            s.pop();
            if (!visited[node]) 
            {
                visited[node] = true;
                comp.push_back(node);
                for (auto& neighbor : adj[node]) 
                {
                    if (!visited[neighbor]) 
                    {
                        s.push(neighbor);
                    }
                }
            }
        }
        components.push_back(comp);
    }
    cout << "Total connected components: " << components.size() << '\n';
    for (int i = 0; i < components.size(); i++) 
    {
        cout << "Component " << i + 1 << ": ";
        for (int node : components[i]) 
        {
            cout << node << " ";
        }
        cout << '\n';
    }
    return 0;
}