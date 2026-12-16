/* Zadanie 1 - Zgadnij liczbe */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int sekret, liczba;
    int proby = 0;

    srand((unsigned)time(NULL));
    sekret = rand() % 100 + 1;

    do {
        printf("Podaj liczbe od 1 do 100: ");
        if (scanf("%d", &liczba) != 1) {
            printf("To nie jest liczba - koniec programu\n");
            return 1;
        }

        if (liczba < 1 || liczba > 100) {
            printf("liczba poza zakresem\n");
        } else {
            proby++;

            if (liczba < sekret)
                printf("wieksza\n");
            else if (liczba > sekret)
                printf("mniejsza\n");
            else
                printf("trafiono; liczba prob: %d\n", proby);
        }
    } while (liczba != sekret);

    return 0;
}