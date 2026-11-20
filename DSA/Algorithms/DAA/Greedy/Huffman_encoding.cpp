#include <bits/stdc++.h>
using namespace std;

//Huffman coding using prioriy queue.
struct Node 
{
    char ch;           
    int freq;         
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}	//Constructor 
};

struct Compare 	//Comparator for min heap structure
{
    bool operator()(Node* a, Node* b) 
	{
        return a->freq > b->freq;
    }
};
//Recursive function to generate the codes
void generateCodes(Node* root, string code, unordered_map<char, string> &codes, int &cost) 
{
    if (!root)	
        return;
    if (!root->left && !root->right) 
	{ 
        codes[root->ch]=code;
        cost+=root->freq*(int)code.size();	//Cost=#bits*freq of data set
    }
    generateCodes(root->left, code+"0",codes,cost);	
    generateCodes(root->right,code+"1",codes,cost);
}

int main() 
{
    unordered_map<char, int> freq = {
        {'a', 5}, {'b', 9}, {'c', 12}, {'d', 13}, {'e', 16}, {'f', 45}
    };
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto &p : freq) 
	{
        pq.push(new Node(p.first, p.second));
    }
    while (pq.size()>1) 
	{
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* merged = new Node('\0', left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        pq.push(merged);
    }
    
    Node* root = pq.top();
    unordered_map<char, string> codes;
    int totalCost = 0;
    generateCodes(root, "",codes,totalCost);
    cout << "Huffman Codes:\n";
    for (auto &entry : codes) 
	{
        cout << entry.first << ": " << entry.second << "\n";
    }
    cout << "Total Huffman Cost: " << totalCost << "\n";
    return 0;
}

