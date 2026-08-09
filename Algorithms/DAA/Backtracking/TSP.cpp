#include <iostream>
#include <vector>
#include <queue>
#include <limits>
using namespace std;

const int N = 5;
const int INF = 1e9;
int nodesExpanded = 0;

struct Node {
    vector<vector<int>> reducedMatrix;
    vector<int> path;
    int cost;
    int level;
    int vertex;

    bool operator>(const Node& other) const {
        return cost > other.cost;
    }
};

int reduceMatrix(vector<vector<int>>& matrix) {
    int reduction = 0;

    // Row reduction
    for (int i = 0; i < N; ++i) {
        int rowMin = INF;
        for (int j = 0; j < N; ++j)
            if (matrix[i][j] < rowMin) rowMin = matrix[i][j];
        if (rowMin != INF && rowMin > 0) {
            reduction += rowMin;
            for (int j = 0; j < N; ++j)
                if (matrix[i][j] != INF)
                    matrix[i][j] -= rowMin;
        }
    }

    // Column reduction
    for (int j = 0; j < N; ++j) {
        int colMin = INF;
        for (int i = 0; i < N; ++i)
            if (matrix[i][j] < colMin) colMin = matrix[i][j];
        if (colMin != INF && colMin > 0) {
            reduction += colMin;
            for (int i = 0; i < N; ++i)
                if (matrix[i][j] != INF)
                    matrix[i][j] -= colMin;
        }
    }

    return reduction;
}

Node createNode(vector<vector<int>> parentMatrix, vector<int> path, int level, int i, int j, int costSoFar) {
    for (int k = 0; k < N; ++k) {
        parentMatrix[i][k] = INF;
        parentMatrix[k][j] = INF;
    }
    parentMatrix[j][0] = INF; // Prevent returning to start prematurely

    int reductionCost = reduceMatrix(parentMatrix);
    Node node = {parentMatrix, path, costSoFar + parentMatrix[i][j] + reductionCost, level, j};
    return node;
}

void solveTSP(vector<vector<int>>& costMatrix) {
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    vector<vector<int>> initialMatrix = costMatrix;
    int initialCost = reduceMatrix(initialMatrix);

    Node root = {initialMatrix, {0}, initialCost, 0, 0};
    pq.push(root);

    int bestCost = INF;
    vector<int> bestPath;

    while (!pq.empty()) 
	{
        Node curr = pq.top(); pq.pop();
        ++nodesExpanded;

        if (curr.level == N - 1) 
		{
            curr.path.push_back(0);
            int finalCost = curr.cost + costMatrix[curr.vertex][0];
            if (finalCost < bestCost) 
			{
                bestCost = finalCost;
                bestPath = curr.path;
            }
            continue;
        }

        for (int j = 0; j < N; ++j) {
            if (curr.reducedMatrix[curr.vertex][j] != INF) 
			{
                vector<int> newPath = curr.path;
                newPath.push_back(j);
                Node child = createNode(curr.reducedMatrix, newPath, curr.level + 1, curr.vertex, j, curr.cost);
                pq.push(child);
            }
        }
    }

    cout << "Optimal Tour: ";
    for (int city : bestPath)
        cout << char('A' + city) << " ";
    cout << "\nTotal Cost: " << bestCost << endl;
    cout << "Nodes Expanded: " << nodesExpanded << endl;
}

int main() {
    vector<vector<int>> costMatrix = {
        {INF, 10, 15, 20, 10},
        {10, INF, 35, 25, 17},
        {15, 35, INF, 30, 28},
        {20, 25, 30, INF, 22},
        {10, 17, 28, 22, INF}
    };

    solveTSP(costMatrix);
    return 0;
}
