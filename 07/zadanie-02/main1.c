#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int kod[4];
    char proba[5];
    int uzyte[4];
    int i, j, los;
    int x = 0;
    int y = 0;
    int proby = 0;

    srand((unsigned)time(NULL));
    los = rand() % 10000;
    for (i = 3; i >= 0; i--) {
        kod[i] = los % 10;
        los = los / 10;
    }

    do {
        printf("Podaj kod (4 cyfry): ");
        scanf("%4s", proba);
        proby++;

        x = 0;
        y = 0;

        for (i = 0; i < 4; i++) {
            uzyte[i] = 0;
            if (proba[i] - '0' == kod[i]) {
                x++;
                y--;
            }
        }

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (proba[i] - '0' == kod[j] && uzyte[j] == 0) {
                    y++;
                    uzyte[j] = 1;
                    break;
                }
            }
        }

        printf("%d | %d\n", x, y);
    } while (x != 4);

    printf("Wygrana! Liczba prob: %d\n", proby);

    return 0;
}