#include<iostream>
using namespace std;

int sumarray(int arr[], int size) {
	if (size == 0) {
		return 0;
	}
	return arr[size - 1] + sumarray(arr, size - 1);
}
int main() {
	int arr[] = { 2,3,4,5,6 };
	int size = 5;
	cout << "sum of all elements= " <<sumarray(arr, size);

}