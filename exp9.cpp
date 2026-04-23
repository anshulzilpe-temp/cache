#include <iostream>
#include <vector>
#include <cstdlib> 
#include <ctime>   

using namespace std;

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

int randomizedPartition(vector<int>& arr, int low, int high) {
    int random_pivot = low + rand() % (high - low + 1);
    
    swap(arr[random_pivot], arr[high]);
    
    return partition(arr, low, high);
}

void randomizedQuickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = randomizedPartition(arr, low, high);
        
        randomizedQuickSort(arr, low, pi - 1);
        randomizedQuickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0)); 
    
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    
    vector<int> arr(n);
    cout << "Enter the elements separated by space:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    randomizedQuickSort(arr, 0, n - 1);
    
    cout << "\nSorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << "\n";
    
    return 0;
}