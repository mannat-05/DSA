#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

typedef vector<pair<int, int>> Skyline;

Skyline mergeSkylines(Skyline& left, Skyline& right) 
{
    Skyline result;
    int h1 = 0, h2 = 0, i = 0, j = 0;
    while (i < left.size() && j < right.size()) 
	{
        int x;
        if (left[i].first < right[j].first) 
		{
            x = left[i].first;
            h1 = left[i].second;
            i++;
        } 
		else if (right[j].first < left[i].first) 
		{
            x = right[j].first;
            h2 = right[j].second;
            j++;
        } 
		else 
		{
            x = left[i].first;
            h1 = left[i].second;
            h2 = right[j].second;
            i++; j++;
        }
        int maxH = max(h1, h2);	//Storing the max height everytime.
        if (result.empty() || result.back().second != maxH)
            result.push_back({x, maxH});
    }
    
	//Accumulating the result.
    while (i < left.size()) result.push_back(left[i++]);
    while (j < right.size()) result.push_back(right[j++]);

    return result;
}

Skyline computeSkyline(vector<vector<int>>& buildings, int l, int r) 
{
    if (l == r) 	//Base case
	{
        return {{buildings[l][0], buildings[l][2]}, {buildings[l][1], 0}};
    }

    int mid = (l + r) / 2;
    Skyline leftSky = computeSkyline(buildings, l, mid);
    Skyline rightSky = computeSkyline(buildings, mid + 1, r);

    return mergeSkylines(leftSky, rightSky);
}

int main() 
{
    vector<vector<int>> buildings = 
	{
        {1, 5, 11}, {2, 7, 6}, {3, 9, 13}, {12, 16, 7}, {14, 25, 3},{19,22,18},{23,29,13},{24,28,4}
    };
    Skyline result = computeSkyline(buildings, 0, buildings.size() - 1);
    cout << "Skyline:\n";
    for (auto& pt : result)
        cout << "[" << pt.first << ", " << pt.second << "]\n";
    return 0;
}
