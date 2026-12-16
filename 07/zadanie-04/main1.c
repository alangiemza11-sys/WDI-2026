#include <stdio.h>

int main(void)
{
    int krag[30];
    int odpadli[30];
    int n, cel, k, i;
    int ile, poz, nr;
    int znaleziono = 0;

    scanf("%d %d", &n, &cel);

    for (k = 1; k <= n && znaleziono == 0; k++) {
        for (i = 0; i < n; i++) {
            krag[i] = i + 1;
        }
        ile = n;
        poz = 0;
        nr = 0;

        while (ile > 1) {
            poz = (poz + k - 1) % ile;
            odpadli[nr] = krag[poz];
            nr++;

            for (i = poz; i < ile - 1; i++) {
                krag[i] = krag[i + 1];
            }
            ile--;
        }

        if (krag[0] == cel) {
            znaleziono = 1;
            printf("Krok: %d\n", k);
            printf("Odpadaja:");
            for (i = 0; i < n - 1; i++) {
                printf(" %d", odpadli[i]);
            }
            printf("\nPozostaje: %d\n", cel);
        }
    }

    if (znaleziono == 0) {
        printf("brak\n");
    }

    return 0;
}