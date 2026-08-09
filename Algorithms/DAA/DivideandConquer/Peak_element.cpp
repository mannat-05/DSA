#include <bits/stdc++.h>

using namespace std;
int findPeakElement(vector<int>& nums) 
{
    int l=0;
    int r=nums.size()-1;
    if (nums.size()==1) return 0;
    while (l<=r) 
	{
        int mid = l+(r-l)/2;
        int left = (mid == 0)?INT_MIN:nums[mid-1];	//Checking the boundary conditions on extreme left.
        int right = (mid == nums.size()-1)?INT_MIN:nums[mid + 1];	//Checking the boundary conditions on extreme right.
        if (nums[mid]>left && nums[mid]>right)
            return mid;
        else if (nums[mid]<right)
            l=mid+1;
        else 
            r=mid-1;
    }
    return -1;
}

int main() 
{
	int n;
	cout<<"Enter the size of array: ";
	cin>>n;
	vector<int> arr(n);
	cout<<"Enter the array elements:";
	for (int i=0;i<n;i++)
	{
		cin>>arr[i];
	}
    cout << "Index of peak element: "<<findPeakElement(arr)<<endl;
    return 0;
}
