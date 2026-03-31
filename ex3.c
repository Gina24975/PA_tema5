#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Funcție pentru interschimbare
void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// Quick Sort pentru a pregăti vectorul pentru căutarea eficientă
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);  // i marchează granița elementelor mai mici decât pivotul
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {  // Dacă elementul curent e mai mic decât pivotul
            i++;  // Mărim zona elementelor mici
            swap(&arr[i], &arr[j]);  // Interschimbăm elementul mic găsit cu primul element din zona "mare"
        }
    }
    // Punem pivotul pe poziția lui corectă
    swap(&arr[i + 1], &arr[high]);
    return i + 1;  // Returnăm poziția unde s-a fixat pivotul
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Funcția care caută perechea folosind doi indici (Two Pointers)
void gasestePereche(int arr[], int n, int sumaCautata) {
    int stanga = 0;  //indice pt cel mai mic element
    int dreapta = n - 1; //si pt cel mai mare
    int gasit = 0;

    while (stanga < dreapta) { //conditia ca indicii sa se intalneasca
        int sumaCurenta = arr[stanga] + arr[dreapta];

        if (sumaCurenta == sumaCautata) {
            printf("Succes! Perechea gasita: %d + %d = %d\n", arr[stanga], arr[dreapta], sumaCautata);
            gasit = 1;
            break; 
        } else if (sumaCurenta < sumaCautata) {
            stanga++; 
        } else {
            dreapta--; 
        }
    }

    if (!gasit) {
        printf("Nu exista nicio pereche in vector care sa formeze suma %d.\n", sumaCautata);
    }
}

int main() {
    int n, suma, continuare = 1;
    
    printf("Introduceti dimensiunea vectorului random: ");
    scanf("%d", &n);

    // Alocare memorie pentru vector
    int *v = (int*)malloc(n * sizeof(int));

    // Generare valori random între -100 și 100
    srand(time(NULL));
    printf("Vectorul generat (nesortat): ");
    for (int i = 0; i < n; i++) {
        v[i] = (rand() % 201) - 100; 
        if (n <= 20)  // Verifică dacă vectorul este mic (maxim 20 de elemente).
            printf("%d ", v[i]);
    }
    printf("\n");

    // Sortăm vectorul (obligatoriu pentru metoda cu 2 indici)
    quickSort(v, 0, n - 1);

    if (n <= 20) {
        printf("Vectorul sortat: ");
        for (int i = 0; i < n; i++) printf("%d ", v[i]);
        printf("\n");
    }

    // Bucla de căutare
    while (continuare) {
        printf("\nCe suma doriti sa cautati in vector? ");
        scanf("%d", &suma);

        gasestePereche(v, n, suma);

        printf("\nDoriti sa mai cautati alta suma? (1-DA / 0-NU): ");
        scanf("%d", &continuare);
    }

    free(v);
    printf("Program incheiat.\n");
    return 0;
}