#include <iostream>
#include <vector>
using namespace std;

bool isSafe(const vector<int>& board, int row, int col) 
{
    for (int i = 0; i < row; ++i)
        if (board[i] == col || abs(board[i] - col) == row - i)	//Checking the column and the diagonal constraint
            return false;  
    return true;
}

void solveNQueens(int n, int row, vector<int>& board) 
{
    if (row == n) 
	{
        for (int col : board) cout << col << " ";
        cout << endl;
        return;
    }
    for (int col = 0; col < n; ++col) 
	{
        if (isSafe(board, row, col)) 
		{
            board[row] = col;	//Stores the columnn position
            solveNQueens(n, row + 1, board);	//Recursive call for each row.
        }
    }
}

int main() 
{
    int n = 4;
    vector<int> board(n, -1);	//initialising each column to -1.
    cout << "Solutions for " << n << "-Queens:\n";
    solveNQueens(n, 0, board);	
    return 0;
}
