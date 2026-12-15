//C++ Program to Check Whether an Array is a Max Heap or Not

// #include <iostream>
// using namespace std;
// bool isMaxHeap(int arr[], int n)
// {
//  for(int i=0;i<n;i++)
// {
//   int l=2*i+1;
//    int r=2*i+2;
//   if(l<n && arr[i]<arr[l])
// return false;
// if(r<n && arr[i]<arr[r])
// return false;
// }
// return true;
// }


// int main()
// {
//     int n;

//     cout << "Enter number of elements: ";
//     cin >> n;

//     int arr[n];

//     cout << "Enter array elements: ";

//     for(int i = 0; i < n; i++)
//     {
//         cin >> arr[i];
//     }

//     if(isMaxHeap(arr, n))
//         cout << "Array represents a Max Heap";
//     else
//         cout << "Array does not represent a Max Heap";

//     return 0;
// }

// c++ program max heap insertion
#include <iostream>
using namespace std;

void maxHeapify(int arr[], int n, int i) {
    int largest = i; 
    int left = 2 * i + 1; 
    int right = 2 * i + 2; 

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        maxHeapify(arr, n, largest); 
    }
}

int main() {
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++)
        cin >> arr[i];

    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeapify(arr, n, i);

    cout << "Max Heap: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    return 0;
}