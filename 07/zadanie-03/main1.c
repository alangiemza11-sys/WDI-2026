#include <stdio.h>

int main(void)
{
    int odw[4] = {1, 3, 9, 27};
    int g[4];
    int i, masa;
    int lewa = 0;
    int prawa = 0;
printf("Podaj mase:");
    scanf("%d", &masa);

    for (g[0] = -1; g[0] <= 1; g[0]++) {
        for (g[1] = -1; g[1] <= 1; g[1]++) {
            for (g[2] = -1; g[2] <= 1; g[2]++) {
                for (g[3] = -1; g[3] <= 1; g[3]++) {
                    if (g[0] * 1 + g[1] * 3 + g[2] * 9 + g[3] * 27 == masa) {

                        printf("Lewa: ");
                        for (i = 0; i < 4; i++) {
                            if (g[i] == -1) {
                                if (lewa > 0) printf(", ");
                                printf("%d", odw[i]);
                                lewa++;
                            }
                        }
                        if (lewa == 0) printf("brak");

                        printf("\nPrawa: ");
                        for (i = 0; i < 4; i++) {
                            if (g[i] == 1) {
                                if (prawa > 0) printf(", ");
                                printf("%d", odw[i]);
                                prawa++;
                            }
                        }
                        if (prawa == 0) printf("brak");

                        printf("\nLiczba odwaznikow: %d\n", lewa + prawa);
                    }
                }
            }
        }
    }

    return 0;
}
