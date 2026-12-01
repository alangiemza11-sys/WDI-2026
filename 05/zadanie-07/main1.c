#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main() {
  int t[10][10][10];
  srand(time(0));
int i, j, k;


  for(i = 0; i < 10; i++)
  for(j = 0; j < 10; j++)
  for(k = 0; k < 10; k++)
  t[i][j][k] = rand() % 10;

  for(i = 0; i < 10; i++) {
    printf("warstwa %d\n", i);
  
  for(j = 0; j < 10; j++){
  for(k = 0; k < 10; k++)
  printf("|%d", t[i][j][k]);
  printf("|\n");
} printf("\n");
 }
 return 0;
}