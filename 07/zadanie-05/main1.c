#include <stdio.h>

int main(void)
{
    int t[12];
    int grupa[12];
    int n, i, liczba, numer;
    int suma, ile;
    int wszystko = 0;
    int ustawienia = 1;
    int znaleziono = 0;

    printf("Podaj parzysta liczbe elementow (2-12): ");
    scanf("%d", &n);

    printf("Podaj %d liczb (1-30): ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &t[i]);
        wszystko = wszystko + t[i];
        ustawienia = ustawienia * 2;
    }

    for (numer = ustawienia - 1; numer > 0 && znaleziono == 0; numer--) {
        liczba = numer;
        for (i = n - 1; i >= 0; i--) {
            grupa[i] = liczba % 2;
            liczba = liczba / 2;
        }

        suma = 0;
        ile = 0;
        for (i = 0; i < n; i++) {
            if (grupa[i] == 1) {
                suma = suma + t[i];
                ile++;
            }
        }

        if (grupa[0] == 1 && ile == n / 2 && suma * 2 == wszystko) {
            znaleziono = 1;
            for (i = 0; i < n; i++) {
                if (grupa[i] == 1) {
                    printf("%d ", i + 1);
                }
            }
            printf("\n");
        }
    }

    if (znaleziono == 0) {
        printf("brak\n");
    }

    return 0;
}