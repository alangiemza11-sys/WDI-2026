#include <stdio.h>

int main() {
    char l[20];
    int i = 0, k;
    int znak = 1;
    long long suma = 0;
    long long iloczyn = 1;
    long long wynik = 0;

    printf("Podaj liczbe: ");
    scanf("%18s", l);

    if (l[0] == '-') {
        i = 1;
        znak = -1;
    }

   
    if (l[i] == '\0') {
        printf("Niepoprawna liczba\n");
        return 0;
    }
    for (k = i; l[k] != '\0'; k++) {
        if (l[k] < '0' || l[k] > '9') {
            printf("Niepoprawna liczba\n");
            return 0;
        }
    }

    for (; l[i] != '\0'; i++) {
        int cyfra = l[i] - '0';
        wynik = wynik * 10 + cyfra;
        suma += cyfra;
        iloczyn *= cyfra;
    }
    wynik = znak * wynik;

    if (suma == wynik && iloczyn == wynik) {
        printf("Oba warunki zachodza\n");
    } else if (suma == wynik) {
        printf("Warunek I zachodzi\n");
    } else if (iloczyn == wynik) {
        printf("Warunek II zachodzi\n");
    } else {
        printf("Nie zachodzi zaden warunek\n");
    }

    return 0;
}