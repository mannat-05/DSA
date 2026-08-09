#include <bits/stdc++.h>
using namespace std;

int main()
{
	int n;
	cout<<"Enter the number of license: ";
	cin>>n;
	cout<<"Enter the rates: ";
	vector<float> rates(n);
	for (int i=0;i<n;i++)
	{
		cin>>rates[i];
	}
	float cost=0;
	sort(rates.begin(),rates.end(),greater<int>());
	cout<<"Order in which license should be bought: ";
	for (int i=0;i<n;i++)
	{
		cout<<rates[i]<<" ";
		cost+=1000*pow(1+(rates[i]/100.0),i);
	}
	cout<<"Total expenditure: "<<cost;
}
