#include <bits/stdc++.h>

using namespace std;

bool compare(const pair<int, int>& a, const pair<int, int>& b) 
{
    return ((float)a.first / a.second) > ((float)b.first / b.second);
}

int main()
{
	int n,W;
	cout<<"Enter the number of items: ";
	cin>>n;
	cout<<"Enter the capacity: ";
	cin>>W;
	vector<pair<int,int>> arr(n);
	cout<<"Enter the values and weights: ";
	for (int i=0;i<n;i++)
	{
		cin>>arr[i].first;
		cin>>arr[i].second;
	}
	sort(arr.begin(),arr.end(),compare);
	float profit=0.0f;
//	for (int j=0;j<n;j++)	
//	{
//		cout<<arr[j].first<<" "<<arr[j].second<<" "<<endl;
//	}
	for (int i=0;i<n;i++)
	{
		if (arr[i].second<W)
		{
			profit+=arr[i].first;
			W-=arr[i].second;
		}
		else
		{
			profit+=(float)arr[i].first/arr[i].second*W;
			break;
		}
	}
	cout<<"Max profit: "<<profit<<endl;
}
