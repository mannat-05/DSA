#include <iostream>
#include <vector>
using namespace std;

int merge(vector<int>& arr, int l, int mid, int r) 
{
    int n1 = mid-l+1;
    int n2 = r-mid;
    int count=0;
    vector<int> a(arr.begin() + l, arr.begin() + mid + 1);
    vector<int> b(arr.begin() + mid + 1, arr.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) 
	{
        if (a[i]<=b[j])
        {
        	arr[k++] = a[i++];
		}
        else
        {
        	arr[k++] = b[j++];
        	count+=a.size()-i;
		}
    }
    while (i < n1)
        arr[k++] = a[i++];
    while (j < n2)
        arr[k++] = b[j++];
    return count;
}
int mergesort(vector<int>& arr, int l, int r) 
{
    if (l >= r)
        return 0;
    int mid = l + (r - l) / 2;
    int lcount=mergesort(arr, l, mid);
    int rcount=mergesort(arr, mid + 1, r);
    int count=merge(arr, l, mid, r);
    return count+lcount+rcount;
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
	int ans=mergesort(nums, 0, nums.size()-1);
	cout<<"No.of inversion pairs:"<<ans;
}
