#include <bits/stdc++.h>
using namespace std;

int main() 
{
    int n,d,tank;
    cout<<"Enter the tank distance: ";
    cin>>tank;
    cout<<"Enter the distance needed to travel: ";
    cin>>d;
    cout << "Enter the number of stops: ";
    cin >> n;
    vector<int> stops(n); 
    cout << "Enter the refuelling stops position:\n";
    for (int i = 0; i < n; i++) 
	{
        cin >> stops[i];
    }
    int i=0,current=0;
    vector<int> ans;
    do
    {
    	while (i<n && (stops[i]-current)<=tank)
    		i++;
    	current=stops[i-1];
    	ans.push_back(current);
	}while (current+tank < d);
	cout<<"Minimum number of refuelling stations required is: "<<ans.size()<<endl;
    cout<<"Positions of refuelling stations are: ";
    for (int i=0;i<ans.size();i++)
    	cout<<ans[i]<<" ";
}
