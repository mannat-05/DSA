#include <iostream>
#include <vector>
using namespace std;

int main()
{
	vector<int>prices={1,5,8,9};
	int n=prices.size();
	vector<int> dp(n+1);
	dp[0]=0;
	for (int i=1;i<=n;i++)
	{
		int temp=0;
		for (int j=0;j<i;j++)
		{
			temp=max(temp,prices[j]+dp[i-j-1]);
			dp[i]=temp;
		}
	}
	cout<<"Max profit: "<<dp[n];
}
