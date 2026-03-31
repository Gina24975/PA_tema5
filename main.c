#include <stdio.h>
#include <stdlib.h>

void print_int(int arr[], int n, char* msg) {
    printf("%s: ", msg);
    for(int i=0; i<n; i++) printf("%d ", arr[i]);
    printf("\n");
}

void swap_int(int *a, int *b)
{ int t = *a; *a = *b; *b = t; }

void bubble_int(int arr[], int n) {
    for(int i=0; i<n-1; i++)  // Repetă procesul de n-1 ori
        for(int j=0; j<n-i-1; j++)  // Parcurge elementele nesortate
            if(arr[j] > arr[j+1]) // Dacă vecinul stâng e mai mare decât cel drept
                swap_int(&arr[j], &arr[j+1]);   // Schimbă-le între ele
}

void insertion_int(int arr[], int n) {
    for(int i=1; i<n; i++) {
        int key = arr[i], j = i-1;  // 'key' este elementul pe care vrem să îl inserăm corect
        while(j >= 0 && arr[j] > key)
        {
            // Cât timp elementele din stânga sunt mai mari decât 'key'
            arr[j+1] = arr[j]; // Mută elementele mai mari cu o poziție la dreapta
            j--; // Mergi spre stânga
        }
            arr[j+1] = key;  // Inserează 'key' în locul liber rămas
    }
}

void selection_int(int arr[], int n) {
    for(int i=0; i<n-1; i++) {
        int m = i;  // Presupunem că primul element nesortat este cel mai mic (minim)
        for(int j=i+1; j<n; j++)
            if(arr[j] < arr[m]) m = j;  // Dacă găsim unul și mai mic, îi reținem poziția în 'm'
        swap_int(&arr[i], &arr[m]);  // Schimbă minimul găsit cu elementul de pe poziția curentă 'i'
    }
}

void merge_int(int arr[], int l, int m, int r) {
    int n1 = m-l+1, n2 = r-m; // Calculează dimensiunile celor două sub-liste
    int L[n1], R[n2]; // Creează vectori temporari pentru stânga (L) și dreapta (R)
    for(int i=0; i<n1; i++) L[i] = arr[l+i]; // Copiază datele în L
    for(int j=0; j<n2; j++) R[j] = arr[m+1+j]; // Copiază datele în R

    int i=0, j=0, k=l; // i pentru L, j pentru R, k pentru vectorul original
    while(i<n1 && j<n2) // Compară elementele din L și R și pune-l pe cel mai mic în 'arr'
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];

    while(i<n1) arr[k++] = L[i++]; // Copiază restul elementelor din L (dacă mai sunt)
    while(j<n2) arr[k++] = R[j++]; // Copiază restul elementelor din R (dacă mai sunt)
}
void mergeSort_int(int arr[], int l, int r)
{
    if(l < r) { // pt oprire: ce putin doua elemente
        int m = l+(r-l)/2;  // gasim mijlocul
        mergeSort_int(arr, l, m); // sortam jumatatea stanga
        mergeSort_int(arr, m+1, r); // cea dreapta
        merge_int(arr, l, m, r); // le imbinam
    }
}

void quick_int(int arr[], int low, int high) {
    if(low < high) {
        int p = arr[high], i = low-1; // Alegem ultimul element ca pivot 'p'
        for(int j=low; j<high; j++) // Mută toate elementele mai mici decât pivotul în stânga
            if(arr[j] < p) swap_int(&arr[++i], &arr[j]);

        swap_int(&arr[i+1], &arr[high]); // Pune pivotul la locul lui final (după elementele mai mici)
        int pi = i+1; // 'pi' este indexul unde s-a fixat pivotul

        quick_int(arr, low, pi-1); // Aplică  pe partea stângă a pivotului
        quick_int(arr, pi+1, high); // Aplică  pe partea dreaptă a pivotului
    }
}

int main() {
    int v[] = {-47, 46, -91, -64, 100, 92, -20, 83, -12, 10};
    int n = 10;
    bubble_int(v, n);
    print_int(v, n, "bubble");

    insertion_int(v, n);
    print_int(v, n, "insertion");

    selection_int(v, n);
    print_int(v, n, "selection");

    merge_int(v, 0, n-1, n);
    print_int(v, n, "Vector sortat prin metoda Merge:  ");

    quick_int(v, 0, n-1);
    print_int(v, n, "Vector  sortat prin Quick: ");


    return 0;
}