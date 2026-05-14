#include<iostream>
using namespace std;

// ================= FIND LARGEST ELEMENT RECURSIVELY =================

int findLargest(int arr[], int n, int index, int largestIndex)
{
    // Base case
    if (index == n)
    {
        return largestIndex;
    }

    // Compare current element with largest
    if (arr[index] > arr[largestIndex])
    {
        largestIndex = index;
    }

    // Recursive call
    return findLargest(arr, n, index + 1, largestIndex);
}

// ================= SUBSET SUM RECURSIVE FUNCTION =================

bool subsetSum(int arr[], int n, int target, int index, int skipIndex, bool used)
{
    // If target becomes 0 and at least one element used
    if (target == 0 && used == true)
    {
        return true;
    }

    // If array finished or target becomes negative
    if (index == n || target < 0)
    {
        return false;
    }

    // Skip the largest element itself
    if (index == skipIndex)
    {
        return subsetSum(arr, n, target, index + 1, skipIndex, used);
    }

    // Include current element
    bool include =
        subsetSum(arr,
            n,
            target - arr[index],
            index + 1,
            skipIndex,
            true);

    // Exclude current element
    bool exclude =
        subsetSum(arr,
            n,
            target,
            index + 1,
            skipIndex,
            used);

    return include || exclude;
}

// ================= MAGIC NUMBER FUNCTION =================

int magicNumber(int arr[], int n)
{
    // Base case
    if (n == 0)
    {
        return -1;
    }

    // Find largest element index recursively
    int largestIndex = findLargest(arr, n, 0, 0);

    int largest = arr[largestIndex];

    // Check subset sum recursively
    bool possible =
        subsetSum(arr, n, largest, 0, largestIndex, false);

    // If subset exists
    if (possible)
    {
        return largest;
    }

    // Remove largest element recursively
    arr[largestIndex] = -1;

    // Recursive call for remaining elements
    return magicNumber(arr, n);
}

// ================= MAIN FUNCTION =================

int main()
{
    int arr[] = { 2, 4, 6, 10, 16 };
    int n = 5;

    int result = magicNumber(arr, n);

    if (result != -1)
    {
        cout << "Magic Number is: " << result << endl;
    }
    else
    {
        cout << "No Magic Number Found!" << endl;
    }

    return 0;
}