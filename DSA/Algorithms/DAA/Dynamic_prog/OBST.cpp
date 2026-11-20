#include <iostream>
#include <vector>
#include <limits>
using namespace std;
// Function to compute OBST cost and root tables
void computeOBST(const vector<double>& p, const vector<double>& q, int n,vector<vector<double>>& e, vector<vector<double>>& w, vector<vector<int>>& root) 
{
    for (int i = 0; i <= n; ++i) 
	{
        e[i][i] = q[i];
        w[i][i] = q[i];
    }
    for (int l = 1; l <= n; ++l) 
	{ // l = length of subtree
        for (int i = 0; i <= n - l; ++i) 
		{
            int j = i + l;
            e[i][j] = numeric_limits<double>::infinity();
            w[i][j] = w[i][j - 1] + p[j] + q[j];	//Callculating the cost of the dummy words
            for (int r = i + 1; r <= j; ++r) 
			{
                double cost = e[i][r - 1] + e[r][j] + w[i][j];
                if (cost < e[i][j]) 
				{
                    e[i][j] = cost;
                    root[i][j] = r;		//Defining the root node
                }
            }
        }
    }
}
// Function to print the OBST structure
void printOBST(const vector<vector<int>>& root, int i, int j, const string& parent, bool isLeft) 
{
    if (i == j) 
	{
        cout << "    " << (isLeft ? "Left" : "Right") << " child of " << parent << ": d" << i << endl;
        return;
    }
    int r = root[i][j];
    string current = "k" + to_string(r);
    if (parent.empty())
        cout << "Root: " << current << endl;
    else
        cout << "    " << (isLeft ? "Left" : "Right") << " child of " << parent << ": " << current << endl;
    printOBST(root, i, r - 1, current, true);
    printOBST(root, r, j, current, false);
}

int main() 
{
    int n = 4;
    vector<double> p = {0, 0.15, 0.10, 0.15, 0.10}; // p[1..n]
    vector<double> q = {0.15, 0.15, 0.05, 0.05, 0.10}; // q[0..n]
    vector<vector<double>> e(n + 2, vector<double>(n + 2, 0));
    vector<vector<double>> w(n + 2, vector<double>(n + 2, 0));
    vector<vector<int>> root(n + 2, vector<int>(n + 2, 0));
    computeOBST(p, q, n, e, w, root);
    cout << "Minimum expected search cost: " << e[0][n] << endl;
    cout << "\nOptimal BST structure:\n";
    printOBST(root, 0, n, "", false);
    return 0;
}
