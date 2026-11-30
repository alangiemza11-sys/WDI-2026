#include <stdio.h>

int main() {
    int i, j;
    int tab[4][4];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            printf("Podaj tablice [%d][%d]: ", i, j);
            scanf("%d", &tab[i][j]);
        }
    }

    printf("\n-----TABLICA----\n");
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            printf("%d\t", tab[i][j]);
        }
        printf("\n");
    }

    return 0;
}