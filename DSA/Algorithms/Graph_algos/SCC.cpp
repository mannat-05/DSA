#include <iostream>
#include <vector>
#include <stack>
using namespace std;

void dfs1(int u, vector<vector<int>>& adj, vector<bool>& visited, stack<int>& finishStack) 
{
    visited[u] = true;
    for (int v : adj[u]) 
	{
        if (!visited[v])
            dfs1(v, adj, visited, finishStack);
    }
    finishStack.push(u);
}

void dfs2(int u, vector<vector<int>>& transpose, vector<bool>& visited, vector<int>& component) 
{
    visited[u] = true;
    component.push_back(u);
    for (int v : transpose[u]) 
	{
        if (!visited[v])
            dfs2(v, transpose, visited, component);
    }
}

int main() 
{
    int V = 8;
    vector<vector<int>> adj(V);
    adj[0] = {1};
    adj[1] = {2};
    adj[2] = {0, 3};
    adj[3] = {4};
    adj[4] = {5};
    adj[5] = {3};
    adj[6] = {5, 7};
    adj[7] = {6};

    vector<bool> visited(V, false);
    stack<int> finishStack;
    for (int i = 0; i < V; ++i) 
	{
        if (!visited[i])
            dfs1(i, adj, visited, finishStack);
    }

    vector<vector<int>> transpose(V);
    for (int u = 0; u < V; ++u) 
	{
        for (int v : adj[u]) 
		{
            transpose[v].push_back(u);
        }
    }

    fill(visited.begin(), visited.end(), false);
    cout << "Strongly Connected Components:\n";
    while (!finishStack.empty()) 
	{
        int u = finishStack.top();
        finishStack.pop();
        if (!visited[u]) 
		{
            vector<int> component;
            dfs2(u, transpose, visited, component);
            for (int v : component)
                cout << v << " ";
            cout << "\n";
        }
    }
    return 0;
}
