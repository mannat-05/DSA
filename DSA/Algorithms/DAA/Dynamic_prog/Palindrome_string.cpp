#include <bits/stdc++.h>
using namespace std;

int minCut(string s) 
{
    int n = s.size();
    vector<int> dp(n, 0);
    vector<vector<bool>> palindrome(n, vector<bool>(n, false));

    for (int i = 0; i < n; ++i) 
	{
        int min_cut = i; //Initialising to max cuts since every individual character is palindrome.
        for (int j = 0; j <= i; ++j) 
		{
            if (s[j] == s[i] && (i - j < 2 || palindrome[j + 1][i - 1])) 
			{
                palindrome[j][i] = true;
                min_cut = (j == 0) ? 0 : min(min_cut, dp[j - 1] + 1);
            }
        }
        dp[i] = min_cut;
    }
    return dp[n - 1];
}

int main() 
{
    string s = "aab";
    cout << "Minimum cuts needed: " << minCut(s) << endl;
    return 0;
}

