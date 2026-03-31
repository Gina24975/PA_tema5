#include <stdio.h>

void print(char arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%c ", arr[i]);
    }
    printf("\n");
}


void reset(char sursa[], char destinatie[], int n) {
    for (int i = 0; i < n; i++) destinatie[i] = sursa[i];
}

// Funcție pentru interschimbare
void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

// 1. BUBBLE SORT
void bubbleSort(char arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) swap(&arr[j], &arr[j + 1]);
}

// 2. INSERTION SORT
void insertionSort(char arr[], int n) {
    for (int i = 1; i < n; i++) {
        char key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 3. SELECTION SORT
void selectionSort(char arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min_idx]) min_idx = j;
        swap(&arr[min_idx], &arr[i]);
    }
}

// 4. MERGE SORT
void merge(char arr[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    char L[n1], R[n2];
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

void mergeSort(char arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// 5. QUICK SORT
int partition(char arr[], int low, int high) {
    char pivot = arr[high];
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

void quickSort(char arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    char orig[] = {'C', 'Y', 'E', 'B', 'D', 'W', 'a', 'O', 's', 'Y'};
    int n = 10;
    char v[10];

    // Test 1: Bubble
    reset(orig, v, n);
    bubbleSort(v, n);
    printf("1. Bubble Sort:    "); print(v, n);

    // Test 2: Insertion
    reset(orig, v, n);
    insertionSort(v, n);
    printf("2. Insertion Sort: "); print(v, n);

    // Test 3: Selection
    reset(orig, v, n);
    selectionSort(v, n);
    printf("3. Selection Sort: "); print(v, n);

    // Test 4: Merge
    reset(orig, v, n);
    mergeSort(v, 0, n - 1);
    printf("4. Merge Sort:     "); print(v, n);

    // Test 5: Quick
    reset(orig, v, n);
    quickSort(v, 0, n - 1);
    printf("5. Quick Sort:     "); print(v, n);

    printf("\nNota: Literele mari apar inaintea celor mici datorita codului ASCII.\n");

    return 0;
}