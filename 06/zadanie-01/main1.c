
#include <stdio.h>

#define MAX 6

int czytaj_rozmiar(void)
{
    int x;
    do {
        printf("Podaj rozmiar (1-%d): ", MAX);
        scanf("%d", &x);
    } while (x < 1 || x > MAX);
    return x;
}

void wczytaj(int m[MAX][MAX], int w, int k)
{
    int i, j;
    for (i = 0; i < w; i++)
        for (j = 0; j < k; j++) {
            printf("[%d][%d] = ", i + 1, j + 1);
            scanf("%d", &m[i][j]);
        }
}

void wypisz(int m[MAX][MAX], int w, int k)
{
    int i, j;
    for (i = 0; i < w; i++) {
        for (j = 0; j < k; j++)
            printf("%6d", m[i][j]);
        printf("\n");
    }
}


int pomnoz(int a[MAX][MAX], int wa, int ka,
           int b[MAX][MAX], int wb, int kb,
           int c[MAX][MAX])
{
    int i, j, x;
    if (ka != wb)
        return -1;
    for (i = 0; i < wa; i++)
        for (j = 0; j < kb; j++) {
            c[i][j] = 0;
            for (x = 0; x < ka; x++)
                c[i][j] += a[i][x] * b[x][j];
        }
    return 0;
}

int main(void)
{
    int a[MAX][MAX], b[MAX][MAX], c[MAX][MAX];
    int wa = 0, ka = 0, wb = 0, kb = 0;
    int opcja;

    do {
        printf("\n1. Wczytaj A\n2. Wczytaj B\n3. Wypisz A i B\n");
        printf("4. Oblicz A*B\n5. Oblicz B*A\n0. Koniec\nWybor: ");
        if (scanf("%d", &opcja) != 1)
            break;

        switch (opcja) {
        case 1:
            printf("Wiersze A. ");  wa = czytaj_rozmiar();
            printf("Kolumny A. ");  ka = czytaj_rozmiar();
            wczytaj(a, wa, ka);
            break;
        case 2:
            printf("Wiersze B. ");  wb = czytaj_rozmiar();
            printf("Kolumny B. ");  kb = czytaj_rozmiar();
            wczytaj(b, wb, kb);
            break;
        case 3:
            printf("A:\n"); wypisz(a, wa, ka);
            printf("B:\n"); wypisz(b, wb, kb);
            break;
        case 4:
            if (pomnoz(a, wa, ka, b, wb, kb, c) == -1)
                printf("Mnozenie niemozliwe (kolumny A != wiersze B).\n");
            else {
                printf("A*B:\n");
                wypisz(c, wa, kb);
            }
            break;
        case 5:
            if (pomnoz(b, wb, kb, a, wa, ka, c) == -1)
                printf("Mnozenie niemozliwe (kolumny B != wiersze A).\n");
            else {
                printf("B*A:\n");
                wypisz(c, wb, ka);
            }
            break;
        }
    } while (opcja != 0);

    return 0;
}
