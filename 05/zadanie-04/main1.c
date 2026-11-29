#include <stdio.h>
#include <ctype.h>

int main() {
    char l[20];
  int i;
  int licznik = 0;
  printf("Podaj wyraz: ");
  scanf("%19s", l);
  for( i = 0; l[i] != '\0'; i++) {
    l[i] = tolower((unsigned char) l[i]);
    if(l[i] == 'a' || l[i] == 'e' || l[i] == 'i' ||  l[i] == 'o' || l[i] == 'u' || l[i] == 'y'){
        licznik++;
    }
  }
  printf("W wyrazie %s jest %d samogłosek", l, licznik);


    return 0;
}