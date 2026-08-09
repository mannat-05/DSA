#include <iostream>
#include <vector>
using namespace std;

bool subsetSum(vector<int>& S, int idx, int currSum, int T) 
{
    if (currSum == T) return true;
    if (idx == S.size() || currSum > T) return false;

    int remSum = 0;
    for (int i = idx; i < S.size(); ++i) remSum += S[i];
    if (currSum + remSum < T) return false;
    if (subsetSum(S, idx + 1, currSum + S[idx], T)) return true;
    if (subsetSum(S, idx + 1, currSum, T)) return true;
    return false;
}

int main() 
{
    vector<int> S = {3,4,5,6,7};
    int T = 12;
    cout << "Subset sum to " << T << ": " << (subsetSum(S, 0, 0, T) ? "Yes" : "No") << endl;
    return 0;
}
