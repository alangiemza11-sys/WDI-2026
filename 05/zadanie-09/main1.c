#include<stdio.h>
#define MAX  6
int m[MAX][MAX];
int w, k;
int i, j;
int wczytaj() {

  printf("Podaj liczbe wierszy (1 - %d): ", MAX);
  scanf("%d", &w);
if(w < 1 || w > MAX) {
  printf("bład");
  return 0;
}


  printf("Podaj liczbe kolumn (1 - %d): ", MAX);
  scanf("%d", &k);
 if(k < 1 || k > MAX) {
  printf("bład");
  return 0;
 }

for(i = 0; i < w; i++) {
  for(j=0; j < k; j++){
    printf("m[%d][%d]:  ", i, j);
    scanf("%d", &m[i][j]);
  }
}

return 1;
}



void wyswietl() {

 for (int i = 0; i < w; i++) {
        for (int j = 0; j < k; j++)
            printf("| %d ", m[i][j]);
        printf("|\n");
    }
}




int main() {

wczytaj();
 printf("\nTwoja macierz:\n");
    wyswietl();
    return 0;


 
}