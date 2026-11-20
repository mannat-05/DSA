#include <bits/stdc++.h>
using namespace std;

int eggDrop(int n, int k) 
{
    vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));
    for (int i = 1; i <= n; ++i) 
	{
        dp[i][0] = 0;
        dp[i][1] = 1;
    }
    for (int j = 1; j <= k; ++j)
        dp[1][j] = j;

    for (int i = 2; i <= n; ++i) 
	{
        for (int j = 2; j <= k; ++j) 
		{
            int low = 1, high = j, res = INT_MAX;
            while (low <= high) 
			{
                int mid = (low + high) / 2;
                int breaks = dp[i - 1][mid - 1];    // Egg breaks
                int not_breaks = dp[i][j - mid];    // Egg does not break
                int worst = 1 + max(breaks, not_breaks);
                res = min(res, worst);
                if (breaks > not_breaks)
                    high = mid - 1;
                else
                    low = mid + 1;
            }
            dp[i][j] = res;
        }
    }
    return dp[n][k];
}

int main() 
{
    int eggs = 5, floors = 100;
    cout << "Minimum number of drops in worst case with "
         << eggs << " eggs and " << floors << " floors is "
         << eggDrop(eggs, floors) << endl;
    return 0;
}

