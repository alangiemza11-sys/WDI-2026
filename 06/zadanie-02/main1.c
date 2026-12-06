#include <stdio.h>

int main(void)
{
    int t[3][3];

    printf("Podaj 9 liczb calkowitych:\n");
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            scanf("%d", &t[i][j]);  }
            
printf("przed Transpozycja:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            printf("%5d", t[i][j]); 
        printf("\n");
    }
    printf("Transpozycja:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            printf("%5d", t[j][i]); 
        printf("\n");
    }
    return 0;
}