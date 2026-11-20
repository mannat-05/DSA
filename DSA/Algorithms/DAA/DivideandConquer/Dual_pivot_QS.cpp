#include <iostream>
#include <vector>
using namespace std;

// Dual Pivot Quick Sort
void dualPivotQuickSort(vector<int>& arr, int low, int high) {
    if (low >= high) return;

    // Choose two pivots
    if (arr[low] > arr[high])
        swap(arr[low], arr[high]);

    int pivot1 = arr[low];
    int pivot2 = arr[high];

    int lt = low + 1;
    int gt = high - 1;
    int i = lt;

    while (i <= gt) 
	{
        if (arr[i] < pivot1) 
		{
            swap(arr[i], arr[lt]);
            lt++;
        } 
		else if (arr[i] > pivot2) 
		{
            swap(arr[i], arr[gt]);
            gt--;
            i--;
        }
        i++;
    }

    // Placing pivots in correct positions
    lt--; gt++;		//Since the pivots move ahead on termination.
    swap(arr[low], arr[lt]);
    swap(arr[high], arr[gt]);

    // Recursively sorting three partitions
    dualPivotQuickSort(arr, low, lt - 1);
    dualPivotQuickSort(arr, lt + 1, gt - 1);
    dualPivotQuickSort(arr, gt + 1, high);
}

int main() 
{
	int n;
	cout<<"Enter the number of elements:";
	cin>>n;
    vector<int> arr(n);
    cout<<"Enter the array elements:";
	for (int i=0;i<n;i++)
	{
		cin>>arr[i];
	}	
    dualPivotQuickSort(arr, 0, arr.size() - 1);

    cout << "Sorted array: ";
    for (int i=0;i<arr.size();i++)
        cout << arr[i] << " ";
    cout << endl;

    return 0;
}
