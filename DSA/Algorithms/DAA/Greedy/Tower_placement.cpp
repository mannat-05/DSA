#include <bits/stdc++.h>
using namespace std;

int main() 
{
    int n;
    cout << "Enter the number of houses: ";
    cin >> n;
    vector<int> houses(n);
    cout << "Enter the positions of houses: ";
    for (int i = 0; i < n; i++) 
	{
        cin >> houses[i];
    }
    vector<int> towers;
    int i = 0;
    while (i<n) 
	{
        int start = houses[i];
        while (i<n && houses[i]<=start+4) 
		{
            i++;
        }
        int pos=houses[i-1];
        towers.push_back(pos);
        while (i<n && houses[i]<=pos+4) 
		{
            i++;
        }
    }
    cout << "Minimum number of towers needed: " << towers.size() << "\n";
    cout << "Towers placed at positions: ";
    for (int pos : towers) cout << pos << " ";
    return 0;
}

