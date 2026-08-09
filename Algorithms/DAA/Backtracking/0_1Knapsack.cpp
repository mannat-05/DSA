#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>

using namespace std;

//0/1 knapsack.
struct Item 
{
    int weight, profit;
    double ratio;
};

struct Node 
{
    int level, profit, weight;
    double bound;
    vector<bool> taken;
    bool operator<(const Node& other) const 
	{
        return bound < other.bound;
    }
};

double bound(Node u, int C, vector<Item>& items) 
{
    if (u.weight >= C) return 0;
    double result = u.profit;
    int j = u.level;
    int totWeight = u.weight;
    while (j < items.size() && totWeight + items[j].weight <= C) 
	{
        totWeight += items[j].weight;
        result += items[j].profit;
        ++j;
    }
    if (j < items.size())
        result += (C - totWeight) * items[j].ratio;
    return result;
}

int main() 
{
    int C = 9;
    vector<Item> items = {{2,3},{2,3},{4,5},{5,6}};
    for (auto& item : items)
        item.ratio = (double)item.profit / item.weight;
    sort(items.begin(), items.end(), [](Item a, Item b) 
	{
        return a.ratio > b.ratio;
    });
    priority_queue<Node> Q;
    Node u, v;
    u.level = 0; u.profit = 0; u.weight = 0; u.taken = vector<bool>(items.size(), false);
    u.bound = bound(u, C, items);
    Q.push(u);
    int maxProfit = 0;
    vector<bool> bestTaken;
    int nodesExpanded = 0;
    while (!Q.empty()) 
	{
        u = Q.top(); Q.pop();
        ++nodesExpanded;
        if (u.bound <= maxProfit || u.level == items.size()) continue;

        v.level = u.level + 1;
        v.weight = u.weight + items[u.level].weight;
        v.profit = u.profit + items[u.level].profit;
        v.taken = u.taken;
        v.taken[u.level] = true;

        if (v.weight <= C && v.profit > maxProfit) 
		{
            maxProfit = v.profit;
            bestTaken = v.taken;
        }
        v.bound = bound(v, C, items);
        if (v.bound > maxProfit) Q.push(v);

        v.weight = u.weight;
        v.profit = u.profit;
        v.taken = u.taken;
        v.bound = bound(v, C, items);
        if (v.bound > maxProfit) Q.push(v);
    }
    cout << "Max Profit: " << maxProfit << "\nItems Taken: ";
    for (int i = 0; i < bestTaken.size(); ++i)
        if (bestTaken[i]) cout << i << " ";
    cout << "\nNodes Expanded: " << nodesExpanded << endl;
    return 0;
}
