#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Funcție pentru generare vector random
void generateRandom(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % 50000;
}

// Funcție pentru copiere vector (ca toți algoritmii să sorteze aceleași date)
void copyArray(int sursa[], int dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = sursa[i];
}

void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) swap(&arr[j], &arr[j + 1]);
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key) { arr[j + 1] = arr[j]; j--; }
        arr[j + 1] = key;
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[m]) m = j;
        swap(&arr[i], &arr[m]);
    }
}

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L); free(R);
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m); mergeSort(arr, m + 1, r); merge(arr, l, m, r);
    }
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = arr[high], i = low - 1;
        for (int j = low; j < high; j++) if (arr[j] < p) swap(&arr[++i], &arr[j]);
        swap(&arr[i + 1], &arr[high]);
        int pi = i + 1;
        quickSort(arr, low, pi - 1); quickSort(arr, pi + 1, high);
    }
}

int main() {
    int n = 50000;
    int *orig = (int*)malloc(n * sizeof(int));
    int *v = (int*)malloc(n * sizeof(int));
    clock_t start, end;
    double cpu_time;

    srand(time(NULL));
    generateRandom(orig, n);

    printf("Inceperea testelor pentru %d elemente:\n\n", n);

    // Test Bubble Sort
    copyArray(orig, v, n);
    start = clock(); bubbleSort(v, n); end = clock();
    printf("Bubble Sort:    %f secunde\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Test Selection Sort
    copyArray(orig, v, n);
    start = clock(); selectionSort(v, n); end = clock();
    printf("Selection Sort: %f secunde\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Test Insertion Sort
    copyArray(orig, v, n);
    start = clock(); insertionSort(v, n); end = clock();
    printf("Insertion Sort: %f secunde\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Test Merge Sort
    copyArray(orig, v, n);
    start = clock(); mergeSort(v, 0, n - 1); end = clock();
    printf("Merge Sort:     %f secunde\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Test Quick Sort
    copyArray(orig, v, n);
    start = clock(); quickSort(v, 0, n - 1); end = clock();
    printf("Quick Sort:     %f secunde\n", (double)(end - start) / CLOCKS_PER_SEC);

    free(orig); free(v);
    return 0;
}