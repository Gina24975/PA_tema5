#include <stdio.h>

void print(double arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.3f  ", arr[i]);
    }
    printf("\n");
}

void reset(double sursa[], double destinatie[], int n) {
    for (int i = 0; i < n; i++) destinatie[i] = sursa[i];
}

void swap(double *a, double *b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}

// 1. BUBBLE SORT
void bubbleSort(double arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) swap(&arr[j], &arr[j + 1]);
}

// 2. INSERTION SORT
void insertionSort(double arr[], int n) {
    for (int i = 1; i < n; i++) {
        double key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 3. SELECTION SORT
void selectionSort(double arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min_idx]) min_idx = j;
        swap(&arr[min_idx], &arr[i]);
    }
}

// 4. MERGE SORT
void merge(double arr[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    double L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(double arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// 5. QUICK SORT
int partition(double arr[], int low, int high) {
    double pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(double arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    double orig[] = {90.675, -60.980, 86.10, 4.99, 30.268, -29.178, -86.586, -51.153, -76.407, 32.169};
    int n = 10;
    double v[10];

    reset(orig, v, n);
    bubbleSort(v, n);
    printf("Bubble Sort:    "); print(v, n);

    reset(orig, v, n);
    insertionSort(v, n);
    printf("Insertion Sort: "); print(v, n);

    reset(orig, v, n);
    selectionSort(v, n);
    printf("Selection Sort: "); print(v, n);

    reset(orig, v, n);
    mergeSort(v, 0, n - 1);
    printf("Merge Sort:     "); print(v, n);


    reset(orig, v, n);
    quickSort(v, 0, n - 1);
    printf("Quick Sort:     "); print(v, n);

    return 0;
}