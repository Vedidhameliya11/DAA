#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
using namespace std;
using namespace std::chrono;

void merge(int arr[], int low, int mid, int high) {
    int n1 = mid - low + 1;
    int n2 = high - mid;

    int *L = new int[n1];
    int *R = new int[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[low + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = low;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(int arr[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);
        merge(arr, low, mid, high);
    }
}

int main() {
    int sizes[] = {100, 1000, 10000, 100000, 1000000};

    cout << "ArraySize\tTime(seconds)\n";

    for (int s : sizes) {
        int *arr = new int[s];
        for (int i = 0; i < s; i++)
            arr[i] = rand();

        auto start = high_resolution_clock::now();
        mergeSort(arr, 0, s - 1);
        auto stop = high_resolution_clock::now();

        duration<double> elapsed = stop - start;
        cout << s << "\t\t" << elapsed.count() << endl;

        delete[] arr;
    }

    return 0;
}
