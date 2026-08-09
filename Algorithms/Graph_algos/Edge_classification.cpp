#include <iostream>
#include <vector>
#include <string>
using namespace std;

enum EdgeType { TREE, BACK, FORWARD, CROSS };

void dfs(int u, vector<vector<int>>& adj, vector<int>& disc, vector<int>& finish, vector<int>& parent, int& time, vector<string>& edgeTypes) {
    disc[u] = ++time;
    for (int v : adj[u]) 
	{
        if (disc[v] == -1) 
		{
            parent[v] = u;
            edgeTypes.push_back("Tree edge: " + to_string(u) + " -> " + to_string(v));
            dfs(v, adj, disc, finish, parent, time, edgeTypes);
        } 
		else if (finish[v] == -1) 
		{
            edgeTypes.push_back("Back edge: " + to_string(u) + " -> " + to_string(v));
        } 
		else if (disc[u] < disc[v]) 
		{
            edgeTypes.push_back("Forward edge: " + to_string(u) + " -> " + to_string(v));
        } 
		else 
		{
            edgeTypes.push_back("Cross edge: " + to_string(u) + " -> " + to_string(v));
        }
    }
    finish[u] = ++time;
}

int main() 
{
    int V = 6;
    vector<vector<int>> adj(V);
    adj[0] = {1, 2};
    adj[1] = {3};
    adj[2] = {3, 4};
    adj[3] = {5};
    adj[4] = {5};
    vector<int> disc(V, -1), finish(V, -1), parent(V, -1);	//Initialising the vertices time to -1.
    vector<string> edgeTypes;
    int time = 0;
    for (int i = 0; i < V; ++i) 
	{
        if (disc[i] == -1) 
		{
            dfs(i, adj, disc, finish, parent, time, edgeTypes);
        }
    }
    cout << "Discovery and Finishing Times:\n";
    for (int i = 0; i < V; ++i) 
	{
        cout << "Node " << i << ": Discovery = " << disc[i] << ", Finish = " << finish[i] << '\n';
    }
    cout << "\nEdge Classifications:\n";
    for (const string& s : edgeTypes) 
	{
        cout << s << '\n';
    }
    return 0;
}
