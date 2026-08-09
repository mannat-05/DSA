#include <bits/stdc++.h>
using namespace std;

int main() 
{
    int n;
    cout << "Enter the number of jobs: ";
    cin >> n;
    vector<pair<int, int>> jobs(n); 
    cout << "Enter the deadline and profit:\n";
    for (int i = 0; i < n; i++) 
	{
        cin >> jobs[i].first >> jobs[i].second;
    }
    sort(jobs.begin(), jobs.end(), [](const pair<int, int>& a, const pair<int, int>& b) 
	{
        return a.second > b.second;
    });
    int maxi = 0;
    for (auto& job : jobs) 
	{
        maxi = max(maxi,job.first);
    }
    vector<int> slot(maxi+1,-1);
    int totalProfit = 0;
    for (int i = 0; i < n; i++) 
	{
        for (int d=jobs[i].first;d>0;d--) 
		{
            if (slot[d]==-1) 
			{  
                slot[d]=i;      
                totalProfit+= jobs[i].second;
                break;
            }
        }
    }
    cout << "Max profit: " << totalProfit << "\n";
    return 0;
}

