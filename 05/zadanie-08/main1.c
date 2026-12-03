#include <stdio.h>

int main(void) {
    int t[3][3][3][3][3];
    int z, s, k, w, r, wybor, nowa;

    int licznik = 0;
    for (z = 0; z < 3; z++)
        for (s = 0; s < 3; s++)
            for (k = 0; k < 3; k++)
                for (w = 0; w < 3; w++)
                    for (r = 0; r < 3; r++)
                       t[z][s][k][w][r] = licznik++;

    do {
        printf("\n1-pokaz, 2-edytuj, 0-koniec: ");
        scanf("%d", &wybor);

        if (wybor == 1 || wybor == 2) {
            printf("Podaj 5 indeksow (0-2): ZBIOR ZESTAW KOSTKA WARSTWA WIERSZ: ");
            scanf("%d %d %d %d %d", &z, &s, &k, &w, &r);

            if (wybor == 1) {
                printf("t[%d][%d][%d][%d][%d] = %d\n", z, s, k, w, r, t[z][s][k][w][r]);
            } else {
              printf("Nowa wartosc: ");
                scanf("%d", &nowa);
                t[z][s][k][w][r] = nowa;
            }
        }
    } while (wybor != 0);

    return 0;
}