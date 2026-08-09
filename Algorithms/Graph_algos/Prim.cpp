#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

typedef pair<int, int> pii; 

void primMST(int V, vector<vector<pii>>& adj) 
{
    vector<bool> inMST(V, false);   
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, 0});
    int mst_weight = 0;

    cout << "Edges in Prim's MST:\n";

    while (!pq.empty()) 
	{
        pii top = pq.top(); pq.pop();
        int weight = top.first;
        int u = top.second;
        if (inMST[u]) continue; 
        inMST[u] = true;
        mst_weight += weight;

        if (weight != 0) 
            cout << "Included vertex: " << u << " with edge weight " << weight << "\n";
        for (size_t i = 0; i < adj[u].size(); i++) 
		{
            int v = adj[u][i].first;
            int w = adj[u][i].second;
            if (!inMST[v]) 
			{
                pq.push({w, v});
            }
        }
    }
    cout << "Total weight of MST: " << mst_weight << "\n";
}

int main() {
    int V = 5;
    vector<vector<pii>> adj(V);

    adj[0].push_back({1, 10});
    adj[1].push_back({0, 10});

    adj[0].push_back({2, 6});
    adj[2].push_back({0, 6});

    adj[0].push_back({3, 5});
    adj[3].push_back({0, 5});

    adj[1].push_back({3, 15});
    adj[3].push_back({1, 15});

    adj[2].push_back({3, 4});
    adj[3].push_back({2, 4});

    primMST(V, adj);

    return 0;
}
