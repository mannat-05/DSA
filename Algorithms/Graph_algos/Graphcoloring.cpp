#include <iostream>
using namespace std;

const int MAX = 10;
int graph[MAX][MAX];
int x[MAX]; // color assignments
int n, m;   // number of vertices and colors

bool isValid(int k) 
{
    for (int j = 0; j < n; j++) 
	{
        if (graph[k][j] == 1 && k!=j && x[k] == x[j])	//if edge exists and adjacent colors are same
            return false;
    }
    return true;
}

void NextValue(int k) 
{
    while (true) 
	{
        x[k] = (x[k] + 1) % (m + 1);
        if (x[k] == 0)	//Node not colored
            return;
        if (isValid(k))
            return;
    }
}

bool GraphColoring(int k) 
{
    while (true) 
	{
        NextValue(k);	//Getting the next value of node to be colored.
        if (x[k] == 0)
            return false;
        if (k == n-1) 
		{
            // Valid coloring found if recursive call reaches last node
            for (int i = 0; i < n; i++)
                cout << "Vertex " << i << " Color " << x[i] << endl;
            cout << "------------------\n";
            return true;
        }
		else 
		{
            if (GraphColoring(k + 1))	//Recursive call for further cases.
                return true;
        }
    }
}

// Test case 1: Possible with 3 colors
void loadPossibleCase() 
{
    n = 4;
    m = 3;
    int temp[4][4] = {
        {0, 1, 1, 0},
        {1, 0, 1, 1},
        {1, 1, 0, 1},
        {0, 1, 1, 0}
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            graph[i][j] = temp[i][j];
}

// Test case 2: Impossible with 2 colors
void loadImpossibleCase() 
{
    n = 4;
    m = 2;
    int temp[4][4] = {
        {0, 1, 1, 1},
        {1, 0, 1, 1},
        {1, 1, 0, 1},
        {1, 1, 1, 0}
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            graph[i][j] = temp[i][j];
}

int main() 
{
    cout << "=== POSSIBLE CASE ===\n";
    loadPossibleCase();
    fill(x, x + MAX, 0);
    if (!GraphColoring(0))
        cout << "No valid coloring found.\n";

    cout << "\n=== IMPOSSIBLE CASE ===\n";
    loadImpossibleCase();
    fill(x, x + MAX, 0);
    if (!GraphColoring(0))
        cout << "No valid coloring found.\n";
    return 0;
}
