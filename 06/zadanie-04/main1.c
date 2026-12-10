
#include <stdio.h>
#include <stdlib.h>   

#define MAX_PILKARZY 20
#define MAX_DRUZYN 4
#define MAX_MECZOW 6
#define MAX_W_DRUZYNIE 5


typedef enum { TRAMPKARZ, JUNIOR, SENIOR } kategoria;

typedef struct {
    char imie[30];
    char nazwisko[30];
    int wiek;
    kategoria kat;
    int druzyna;   
    int aktywny;   
} pilkarz;

typedef struct {
    char nazwa[30];
    kategoria kat;
    int gracze[MAX_W_DRUZYNIE];   
    int liczba;
} druzyna;



typedef enum { ZAPLANOWANY, ROZEGRANY, ODWOLANY } stan_meczu;
typedef enum { WYGRANA, PRZEGRANA, REMIS } rezultat;

typedef struct {
    int gole1;
    int gole2;
} wynik;

typedef struct {
    int d1, d2;          
    stan_meczu stan;
    union {
        wynik w;         
        char powod[50];  
    } dane;
} mecz;



typedef struct {
    int utworzona;
    kategoria kat;
    int druzyny[MAX_DRUZYN];
    int liczba_druzyn;
    mecz mecze[MAX_MECZOW];
    int liczba_meczow;
} liga;



pilkarz pilkarze[MAX_PILKARZY];
druzyna druzyny[MAX_DRUZYN];
int liczba_druzyn = 0;
liga lg;



void wypisz_kat(kategoria k)
{
    if (k == TRAMPKARZ) printf("TRAMPKARZ");
    if (k == JUNIOR)    printf("JUNIOR");
    if (k == SENIOR)    printf("SENIOR");
}

void wypisz_rezultat(rezultat r)
{
    if (r == WYGRANA)   printf("WYGRANA");
    if (r == PRZEGRANA) printf("PRZEGRANA");
    if (r == REMIS)     printf("REMIS");
}

/* zamiast strcpy z string.h */
void kopiuj(char cel[], char zrodlo[])
{
    int i = 0;
    while (zrodlo[i] != '\0') {
        cel[i] = zrodlo[i];
        i++;
    }
    cel[i] = '\0';
}


int kategoria_z_wieku(int wiek)
{
    if (wiek < 10) return -1;
    if (wiek <= 14) return TRAMPKARZ;
    if (wiek <= 18) return JUNIOR;
    return SENIOR;
}

int czytaj_int(void)
{
    int x, c;
    if (scanf("%d", &x) == 1)
        return x;
    c = getchar();
    while (c != '\n' && c != EOF)
        c = getchar();
    if (c == EOF)
        return 0;   
    return -1;
}

int wybierz_pilkarza(void)
{
    int n;
    printf("Numer pilkarza: ");
    n = czytaj_int() - 1;
    if (n < 0 || n >= MAX_PILKARZY || !pilkarze[n].aktywny) {
        printf("Nie ma takiego pilkarza.\n");
        return -1;
    }
    return n;
}

int wybierz_druzyne(void)
{
    int n;
    printf("Numer druzyny: ");
    n = czytaj_int() - 1;
    if (n < 0 || n >= liczba_druzyn) {
        printf("Nie ma takiej druzyny.\n");
        return -1;
    }
    return n;
}

int wybierz_mecz(void)
{
    int n;
    printf("Numer meczu: ");
    n = czytaj_int() - 1;
    if (n < 0 || n >= lg.liczba_meczow) {
        printf("Nie ma takiego meczu.\n");
        return -1;
    }
    return n;
}

int wybierz_kategorie(void)
{
    int k;
    printf("Kategoria (0-TRAMPKARZ, 1-JUNIOR, 2-SENIOR): ");
    k = czytaj_int();
    if (k < 0 || k > 2) {
        printf("Zla kategoria.\n");
        return -1;
    }
    return k;
}

rezultat rezultat_pierwszej(wynik w)
{
    if (w.gole1 > w.gole2) return WYGRANA;
    if (w.gole1 < w.gole2) return PRZEGRANA;
    return REMIS;
}



void wypisz_pilkarza(pilkarz p)
{
    printf("%s %s, %d lat, ", p.imie, p.nazwisko, p.wiek);
    wypisz_kat(p.kat);
    if (p.druzyna >= 0)
        printf(", druzyna: %s", druzyny[p.druzyna].nazwa);
    printf("\n");
}

void wypisz_mecz(mecz m, char n1[], char n2[])
{
    printf("%s - %s: ", n1, n2);
    if (m.stan == ZAPLANOWANY)
        printf("zaplanowany\n");
    if (m.stan == ROZEGRANY) {
        printf("%d:%d (%s: ", m.dane.w.gole1, m.dane.w.gole2, n1);
        wypisz_rezultat(rezultat_pierwszej(m.dane.w));
        printf(")\n");
    }
    if (m.stan == ODWOLANY)
        printf("odwolany, powod: %s\n", m.dane.powod);
}

void lista_pilkarzy(void)
{
    int i, ile = 0;
    for (i = 0; i < MAX_PILKARZY; i++)
        if (pilkarze[i].aktywny) {
            printf("%d. ", i + 1);
            wypisz_pilkarza(pilkarze[i]);
            ile++;
        }
    if (ile == 0) printf("Brak pilkarzy.\n");
}

void lista_druzyn(void)
{
    int i, j, p;
    if (liczba_druzyn == 0) printf("Brak druzyn.\n");
    for (i = 0; i < liczba_druzyn; i++) {
        printf("%d. %s (", i + 1, druzyny[i].nazwa);
        wypisz_kat(druzyny[i].kat);
        printf("), pilkarzy: %d/%d\n", druzyny[i].liczba, MAX_W_DRUZYNIE);
        for (j = 0; j < druzyny[i].liczba; j++) {
            p = druzyny[i].gracze[j];
            printf("   %d. %s %s\n", p + 1, pilkarze[p].imie, pilkarze[p].nazwisko);
        }
    }
}

void terminarz(void)
{
    int i;
    if (lg.utworzona) {
        printf("Liga kategorii ");
        wypisz_kat(lg.kat);
        printf(", druzyn: %d\n", lg.liczba_druzyn);
    }
    if (lg.liczba_meczow == 0) {
        printf("Brak meczow.\n");
        return;
    }
    for (i = 0; i < lg.liczba_meczow; i++) {
        printf("%d. ", i + 1);
        wypisz_mecz(lg.mecze[i], druzyny[lg.mecze[i].d1].nazwa,
                    druzyny[lg.mecze[i].d2].nazwa);
    }
}



void przyklady(void)
{
    pilkarz p = { "Jan", "Kowalski", 12, TRAMPKARZ, -1, 1 };
    druzyna d = { "Orliki", TRAMPKARZ, { 0 }, 1 };
    mecz m1, m2;

    p.kat = kategoria_z_wieku(p.wiek);

    printf("Pilkarz: ");
    wypisz_pilkarza(p);
    printf("Druzyna: %s (", d.nazwa);
    wypisz_kat(d.kat);
    printf("), sklad: %s %s\n", p.imie, p.nazwisko);

    m1.stan = ROZEGRANY;
    m1.dane.w.gole1 = 3;
    m1.dane.w.gole2 = 1;

    m2.stan = ODWOLANY;
    kopiuj(m2.dane.powod, "ulewa");

    printf("Mecz rozegrany: ");
    wypisz_mecz(m1, "Orliki", "Zaki");
    printf("Mecz odwolany: ");
    wypisz_mecz(m2, "Orliki", "Lwy");
}



void dodaj_pilkarza(void)
{
    int i, wolne = -1, kat;
    pilkarz p;

    for (i = 0; i < MAX_PILKARZY; i++)
        if (!pilkarze[i].aktywny && wolne == -1)
            wolne = i;
    if (wolne == -1) {
        printf("Limit %d pilkarzy osiagniety.\n", MAX_PILKARZY);
        return;
    }

    printf("Imie: ");     scanf("%29s", p.imie);
    printf("Nazwisko: "); scanf("%29s", p.nazwisko);
    printf("Wiek: ");     p.wiek = czytaj_int();
    kat = kategoria_z_wieku(p.wiek);
    if (kat < 0) {
        printf("Za mlody (minimum 10 lat).\n");
        return;
    }
    p.kat = kat;
    p.druzyna = -1;
    p.aktywny = 1;
    pilkarze[wolne] = p;
    printf("Dodano pilkarza nr %d (", wolne + 1);
    wypisz_kat(p.kat);
    printf(").\n");
}

void edytuj_pilkarza(void)
{
    int n, kat;
    pilkarz nowy;

    lista_pilkarzy();
    n = wybierz_pilkarza();
    if (n < 0) return;

    nowy = pilkarze[n];   /* kopia - zapiszemy ja dopiero po sprawdzeniu */
    printf("Nowe imie: ");     scanf("%29s", nowy.imie);
    printf("Nowe nazwisko: "); scanf("%29s", nowy.nazwisko);
    printf("Nowy wiek: ");     nowy.wiek = czytaj_int();
    kat = kategoria_z_wieku(nowy.wiek);
    if (kat < 0) {
        printf("Za mlody (minimum 10 lat).\n");
        return;
    }
    if (nowy.druzyna >= 0 && kat != (int)druzyny[nowy.druzyna].kat) {
        printf("Nowy wiek zmienia kategorie, a pilkarz jest w druzynie innej kategorii.\n");
        return;
    }
    nowy.kat = kat;
    pilkarze[n] = nowy;
    printf("Zapisano zmiany.\n");
}

void usun_pilkarza(void)
{
    int n;
    lista_pilkarzy();
    n = wybierz_pilkarza();
    if (n < 0) return;
    if (pilkarze[n].druzyna >= 0) {
        printf("Najpierw usun pilkarza z druzyny.\n");
        return;
    }
    pilkarze[n].aktywny = 0;
    printf("Usunieto pilkarza.\n");
}



void utworz_druzyne(void)
{
    int k;
    druzyna d;

    if (liczba_druzyn >= MAX_DRUZYN) {
        printf("Limit %d druzyn osiagniety.\n", MAX_DRUZYN);
        return;
    }
    printf("Nazwa druzyny: ");
    scanf("%29s", d.nazwa);
    k = wybierz_kategorie();
    if (k < 0) return;
    d.kat = k;
    d.liczba = 0;
    druzyny[liczba_druzyn] = d;
    liczba_druzyn++;
    printf("Utworzono druzyne nr %d.\n", liczba_druzyn);
}

void dodaj_do_druzyny(void)
{
    int d, p;

    lista_druzyn();
    d = wybierz_druzyne();
    if (d < 0) return;
    lista_pilkarzy();
    p = wybierz_pilkarza();
    if (p < 0) return;

    if (pilkarze[p].druzyna >= 0) {
        printf("Pilkarz juz nalezy do druzyny.\n");
        return;
    }
    if (druzyny[d].liczba >= MAX_W_DRUZYNIE) {
        printf("Druzyna jest pelna (max %d).\n", MAX_W_DRUZYNIE);
        return;
    }
    if (pilkarze[p].kat != druzyny[d].kat) {
        printf("Inna kategoria wiekowa.\n");
        return;
    }
    druzyny[d].gracze[druzyny[d].liczba] = p;
    druzyny[d].liczba++;
    pilkarze[p].druzyna = d;
    printf("Dodano pilkarza do druzyny.\n");
}

void usun_z_druzyny(void)
{
    int d, p, i, j;

    lista_druzyn();
    d = wybierz_druzyne();
    if (d < 0) return;
    p = wybierz_pilkarza();
    if (p < 0) return;
    if (pilkarze[p].druzyna != d) {
        printf("Ten pilkarz nie gra w tej druzynie.\n");
        return;
    }
    for (i = 0; i < druzyny[d].liczba; i++)
        if (druzyny[d].gracze[i] == p) {
            for (j = i; j < druzyny[d].liczba - 1; j++)
                druzyny[d].gracze[j] = druzyny[d].gracze[j + 1];
            druzyny[d].liczba--;
            break;
        }
    pilkarze[p].druzyna = -1;
    printf("Usunieto pilkarza z druzyny.\n");
}


void utworz_mecz(void)
{
    int a, b;
    mecz m;

    if (lg.liczba_meczow >= MAX_MECZOW) {
        printf("Limit %d meczow osiagniety.\n", MAX_MECZOW);
        return;
    }
    lista_druzyn();
    printf("Pierwsza druzyna. ");
    a = wybierz_druzyne();
    if (a < 0) return;
    printf("Druga druzyna. ");
    b = wybierz_druzyne();
    if (b < 0) return;

    if (a == b) {
        printf("Druzyny musza byc rozne.\n");
        return;
    }
    if (druzyny[a].kat != druzyny[b].kat) {
        printf("Druzyny maja rozne kategorie.\n");
        return;
    }
    if (lg.utworzona && druzyny[a].kat != lg.kat) {
        printf("Liga jest dla innej kategorii.\n");
        return;
    }
    m.d1 = a;
    m.d2 = b;
    m.stan = ZAPLANOWANY;
    lg.mecze[lg.liczba_meczow] = m;
    lg.liczba_meczow++;
    printf("Utworzono mecz nr %d.\n", lg.liczba_meczow);
}

void wpisz_wynik(void)
{
    int n, g1, g2;

    terminarz();
    n = wybierz_mecz();
    if (n < 0) return;
    if (lg.mecze[n].stan != ZAPLANOWANY) {
        printf("Ten mecz ma juz ustalony stan.\n");
        return;
    }
    printf("Gole pierwszej druzyny: "); g1 = czytaj_int();
    printf("Gole drugiej druzyny: ");   g2 = czytaj_int();
    if (g1 < 0 || g2 < 0) {
        printf("Zla liczba goli.\n");
        return;
    }
    lg.mecze[n].dane.w.gole1 = g1;
    lg.mecze[n].dane.w.gole2 = g2;
    lg.mecze[n].stan = ROZEGRANY;
    printf("Rezultat %s: ", druzyny[lg.mecze[n].d1].nazwa);
    wypisz_rezultat(rezultat_pierwszej(lg.mecze[n].dane.w));
    printf("\n");
}

void odwolaj_mecz(void)
{
    int n;

    terminarz();
    n = wybierz_mecz();
    if (n < 0) return;
    if (lg.mecze[n].stan != ZAPLANOWANY) {
        printf("Ten mecz ma juz ustalony stan.\n");
        return;
    }
    printf("Powod odwolania: ");
    scanf(" %49[^\n]", lg.mecze[n].dane.powod);
    lg.mecze[n].stan = ODWOLANY;
    printf("Mecz odwolany.\n");
}



void utworz_lige(void)
{
    int k, i, j, n = 0;
    mecz tmp;

    k = wybierz_kategorie();
    if (k < 0) return;

    lg.liczba_druzyn = 0;
    for (i = 0; i < liczba_druzyn; i++)
        if ((int)druzyny[i].kat == k) {
            lg.druzyny[lg.liczba_druzyn] = i;
            lg.liczba_druzyn++;
        }

    if (lg.liczba_druzyn < 2) {
        printf("Za malo druzyn w tej kategorii (potrzeba co najmniej 2).\n");
        return;
    }

    lg.utworzona = 1;
    lg.kat = k;

   
    for (i = 0; i < lg.liczba_druzyn; i++)
        for (j = i + 1; j < lg.liczba_druzyn; j++) {
            lg.mecze[n].d1 = lg.druzyny[i];
            lg.mecze[n].d2 = lg.druzyny[j];
            lg.mecze[n].stan = ZAPLANOWANY;
            n++;
        }
    lg.liczba_meczow = n;

   
    printf("Podaj dowolna liczbe do losowania: ");
    srand(czytaj_int());
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = lg.mecze[i];
        lg.mecze[i] = lg.mecze[j];
        lg.mecze[j] = tmp;
    }

    printf("Utworzono lige i wygenerowano %d meczow:\n", n);
    terminarz();
}



int main(void)
{
    int opcja;

    do {
        printf("\n===== LIGA =====\n");
        printf(" 1. Dodaj pilkarza\n 2. Edytuj pilkarza\n 3. Usun pilkarza\n");
        printf(" 4. Lista pilkarzy\n 5. Utworz druzyne\n 6. Dodaj pilkarza do druzyny\n");
        printf(" 7. Usun pilkarza z druzyny\n 8. Lista druzyn\n 9. Utworz mecz\n");
        printf("10. Wpisz wynik meczu\n11. Odwolaj mecz\n12. Utworz lige i wygeneruj mecze\n");
        printf("13. Terminarz i wyniki\n14. Przyklady (etap 1-2)\n 0. Koniec\n");
        printf("Wybor: ");
        opcja = czytaj_int();

        switch (opcja) {
        case 1:  dodaj_pilkarza();   break;
        case 2:  edytuj_pilkarza();  break;
        case 3:  usun_pilkarza();    break;
        case 4:  lista_pilkarzy();   break;
        case 5:  utworz_druzyne();   break;
        case 6:  dodaj_do_druzyny(); break;
        case 7:  usun_z_druzyny();   break;
        case 8:  lista_druzyn();     break;
        case 9:  utworz_mecz();      break;
        case 10: wpisz_wynik();      break;
        case 11: odwolaj_mecz();     break;
        case 12: utworz_lige();      break;
        case 13: terminarz();        break;
        case 14: przyklady();        break;
        case 0:  break;
        default: printf("Nie ma takiej opcji.\n");
        }
    } while (opcja != 0);

    return 0;
}