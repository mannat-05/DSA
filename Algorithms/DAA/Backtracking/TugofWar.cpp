#include <iostream>
#include <vector>
#include <cmath>
#include <climits>
using namespace std;

int minDiff = INT_MAX;	//Declared globally
vector<int> bestA, bestB;

void tugOfWar(vector<int>& arr, int idx, vector<int>& A, vector<int>& B, int sumA, int sumB) 
{
    if (idx == arr.size()) //Terminating condition
	{
        if (abs(sumA - sumB) < minDiff) 
		{
            minDiff = abs(sumA - sumB);
            bestA = A;
            bestB = B;
        }
        return;
    }
    //Like subset picking or not picking but in 2 different sets.
    A.push_back(arr[idx]);
    tugOfWar(arr, idx + 1, A, B, sumA + arr[idx], sumB);	//Recursive call for A
    A.pop_back();
	//Summing elements as we add
    B.push_back(arr[idx]);
    tugOfWar(arr, idx + 1, A, B, sumA, sumB + arr[idx]);	//Recursive call for B
    B.pop_back();
}

int main() 
{
    vector<int> arr = {3, 1, 4, 2, 2};
    vector<int> A, B;
    tugOfWar(arr, 0, A, B, 0, 0);	
    cout << "Subset A: ";
    for (int x : bestA) cout << x << " ";
    cout << "\nSubset B: ";
    for (int x : bestB) cout << x << " ";
    cout << "\nMin Difference: " << minDiff << endl;
    return 0;
}
