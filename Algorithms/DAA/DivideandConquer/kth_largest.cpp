#include <iostream>
#include <vector>
using namespace std;

void merge(vector<int>& arr, int l, int mid, int r) 
{
    int n1 = mid - l + 1;
    int n2 = r - mid;
    vector<int> a(arr.begin() + l, arr.begin() + mid + 1);
    vector<int> b(arr.begin() + mid + 1, arr.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) 
	{
        if (a[i] >= b[j])
            arr[k++] = b[j++];
        else
            arr[k++] = a[i++];
    }
    while (i < n1)
        arr[k++] = a[i++];
    while (j < n2)
        arr[k++] = b[j++];
}
void mergesort(vector<int>& arr, int l, int r) 
{
    if (l >= r)
        return;
    int mid = l + (r - l) / 2;
    mergesort(arr, l, mid);
    mergesort(arr, mid + 1, r);
    merge(arr, l, mid, r);
}

int main() 
{
	int n,k;
	cout<<"Enter the size of array:";
	cin>>n;
	vector<int>nums(n);
	cout<<"Enter the array elements:";
	for (int i=0;i<n;i++)
	{
		cin>>nums[i];
	}
    cout<<"Enter the value of k:";
    cin>>k;
    if (k>n && k<0)
    	cout<<"Enter a valid input";
    else
    {
    	mergesort(nums, 0, nums.size() - 1);
    	cout<<"Sorted array:\n";
	    for (int i=0;i<n;i++)
	        cout<<nums[i]<<" ";
	    cout<<"\nkth largest element: "<<nums[k-1];
	}
}
