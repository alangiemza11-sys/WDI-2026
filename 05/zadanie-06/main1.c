#include<stdio.h>
int main() {
    int i, j, k;
    int tab[4][4];
int tmp;
for(i=0; i < 4; i++) {
    for(j = 0; j < 4; j++) {
        printf("Podaj tablice [%d][%d]: ", i, j);
        scanf("%d", &tab[i][j] );
    }
}
for(i=0; i < 4; i++) {
    for(j = 0; j < 4; j++) {
        for(k = 0; k < 3 - j; k++ ) {
       if(tab[i][k] > tab[i][k + 1]) {
tmp = tab[i][k];
tab[i][k] = tab[i][k + 1];
tab[i][k + 1] = tmp;

       }

        } 
    }
}






printf("-----TABLICA----\n");
for(i=0; i < 4; i++) {
printf("\n");
    for(j = 0; j < 4; j++) {
        printf("%d\t", tab[i][j]);
    }

}
return 0;
}