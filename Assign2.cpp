#include <iostream>
#include <vector>
#include <omp.h>
#include <bits/stdc++.h>
using namespace std;

void bubbleSeq(vector<int> &arr) {
    int n = arr.size();

    for(int i=0; i<n-1; i++) {
        
        bool isSwapped = false;
        for(int j=0; j<n-1; j++) {
            if(arr[j] > arr[j+1])
                swap(arr[j], arr[j+1]);
                isSwapped = true;
        }

        if(!isSwapped)
            break;
    }
}

void bubblePar(vector<int> &arr) {
    int n = arr.size();

    for(int i=0; i<n-1; i++) {

        #pragma omp parallel for
        for(int j=(i%2); j<n-1; j+=2) {
            if(arr[j] > arr[j+1])
                swap(arr[j], arr[j+1]);
        }
    }
}

void merge(vector<int> &arr, int left, int mid, int right) {
    vector<int> temp(right - left + 1);
    int ptr = 0, i = left, j = mid + 1;

    while(i <= mid && j <= right)
    {
        if(arr[i] < arr[j])
            temp[ptr++] = arr[i++];
        else
            temp[ptr++] = arr[j++];
    }

    while(i <= mid) {
        temp[ptr++] = arr[i++];
    }

    while(j <= right)
        temp[ptr++] = arr[j++];

    for(int i=0; i<right-left+1; i++) {
        arr[i+left] = temp[i];
    }
}

void mergeSeq(vector<int> &arr, int left, int right) {
    if(left >= right)
        return;

    int mid = left + (right-left)/2;
    mergeSeq(arr, left, mid);
    mergeSeq(arr, mid+1, right);
    merge(arr, left, mid, right);
}

void mergePar(vector<int> &arr, int left, int right) {
    if(left >= right)
        return;

    if(left - right < 500) {
        mergeSeq(arr, left, right);
    }

    int mid = left + (right-left)/2;

    #pragma omp tast shared(arr);
    mergePar(arr, left, mid);

    #pragma omp tast shared(arr);
    mergePar(arr, mid+1, right);

    #pragma omp taskwait
    merge(arr, left, mid, right);
}

int main()
{
    int n = 1000;
    vector<int> arr(n);

    for(int i=0; i<n; i++) {
        arr[i] = rand() % 10000;
    }

    double t1, t2;

    t1 = omp_get_wtime();
    vector<int> arrCopy1 = arr;
    bubbleSeq(arrCopy1);
    t2 = omp_get_wtime();
    // printArray(arrCopy1);
    cout << "Time taken by sequential bubble sort: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    vector<int> arrCopy2 = arr;
    bubblePar(arrCopy2);
    t2 = omp_get_wtime();
    // printArray(arrCopy2);
    cout << "Time taken by parallel bubble sort: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    vector<int> arrCopy3 = arr;
    mergeSeq(arrCopy3, 0, n-1);
    t2 = omp_get_wtime();
    // printArray(arrCopy3);
    cout << "Time taken by sequential merge sort: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    vector<int> arrCopy4 = arr;
    #pragma omp parallel
    {
        #pragma omp single
        {
            mergePar(arrCopy4, 0, n-1);
        }
    }
    t2 = omp_get_wtime();
    // printArray(arrCopy4);
    cout << "Time taken by parallel merge sort: " << t2 - t1 << " seconds" << endl;

    cout << "Hello" << endl;
    return 0;
}