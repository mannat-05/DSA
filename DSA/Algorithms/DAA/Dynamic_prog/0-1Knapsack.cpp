#include <bits/stdc++.h>
using namespace std;

int knapsackDP(int W, vector<int>& wt, vector<int>& val, int n) 
{
    vector<vector<int>> dp(n+1, vector<int>(W+1, 0));

    for (int i = 1; i <= n; i++) 
	{
        for (int w = 1; w <= W; w++) 
		{	
            if (wt[i-1] <= w) //if existing profit is less then override otherwise remains same.
			{
                dp[i][w] = max(dp[i-1][w], dp[i-1][w - wt[i-1]] + val[i-1]);
            } 
			else 
			{
                dp[i][w] = dp[i-1][w];
            }
        }
    }
    return dp[n][W];
}

int main() 
{
    int W = 16; // capacity
    vector<int> wt = {2, 5, 10, 5};
    vector<int> val = {40, 30, 50, 10};
    int n = wt.size();
    cout << "Maximum profit = " << knapsackDP(W, wt, val, n) << endl;
    return 0;
}
