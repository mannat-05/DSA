#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//Kruskal's algorithm
struct Edge 
{
    int u, v, weight;
    bool operator<(const Edge& other) const 
	{
        return weight < other.weight;
    }
};

class DSU 
{
    vector<int> parent, rank;
public:
    DSU(int n) : parent(n), rank(n, 0) 
	{
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) 
	{
        return parent[x] = (parent[x] == x ? x : find(parent[x]));
    }
    bool unite(int x, int y) 
	{
        int xr = find(x), yr = find(y);
        if (xr == yr) return false;
        if (rank[xr] < rank[yr]) swap(xr, yr);
        parent[yr] = xr;
        if (rank[xr] == rank[yr]) rank[xr]++;
        return true;
    }
};

int main() 
{
    int V = 5;
    vector<Edge> edges = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5},
        {1, 3, 15}, {2, 3, 4}
    };
    sort(edges.begin(), edges.end());
    DSU dsu(V);
    int mst_weight = 0;
    cout << "Edges in Kruskal's MST:\n";
    for (Edge& e : edges) 
	{
        if (dsu.unite(e.u, e.v)) 	//Checking if 2 edges can be joined or not.
		{
            cout << e.u << " - " << e.v << " : " << e.weight << "\n";
            mst_weight += e.weight;
        }
    }
    cout << "Total weight: " << mst_weight << "\n";
    return 0;
}
