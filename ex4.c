#include <stdio.h>
#include <string.h>

// Definim o structura pentru a tine numele si timpul impreuna
typedef struct {
    char nume[50];
    double timp;
    int loc;
} Alergator;

void sorteazaAlergatori(Alergator arr[], int n) {
    int i, j, min_idx;
    Alergator temp;

    // Selection Sort bazat pe timp
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j].timp < arr[min_idx].timp) {
                min_idx = j;
            }
        }
        // Interschimbam structurile cu totul
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
}

int main() {
    int n = 10;
    // Initializam lista de alergatori
    Alergator lista[] = {
        {"George", 10.22}, {"Ana", 8.75}, {"Ion", 9.12}, {"Maria", 8.90},
        {"Vlad", 11.05}, {"Elena", 9.45}, {"Radu", 10.10}, {"Sofia", 8.82},
        {"Matei", 12.30}, {"Laura", 9.15}
    };

    // 1. Sortam lista crescator dupa timp (cel mai mic timp = locul 1)
    sorteazaAlergatori(lista, n);

    // 2. Atribuim locurile si afisam rezultatul final
    printf("Clasament Final:\n");
    printf("---------------------------\n");
    for (int i = 0; i < n; i++) {
        lista[i].loc = i + 1; // Indexul + 1 devine locul in clasament
        printf("Locul %d: %s\n", lista[i].loc, lista[i].nume);
    }
    printf("---------------------------\n");

    return 0;
}