#include<iostream>
using namespace std;
int maxnum(int arr[], int size) {
	if (size == 1) {
		return arr[0];
	}
	int restofarr = maxnum(arr + 1, size - 1); {
		if (arr[0] > restofarr) {
			return arr[0];
		}
		else {
			return restofarr;
		}
	}
}
int main() {
	int arr[] = { 1,3,4,5,6 };
	int size = 5;
	cout << "max num" << maxnum(arr, size);
	return 0;
}