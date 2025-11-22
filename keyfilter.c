#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

const int MAX_DELKA = 101;
void jeden_argument();
void prazdny_argument();
void orez_nl(char *s);
void tiskniEnable(bool *mnozina_shodnych);
void kopiruj(char *cil, const char *zdroj);
// void nasledujiciPismeno(bool *mnozina);

int main(int argc, char *argv[])
{

    if (argc > 2)
    {
        fprintf(stderr, "Prilis mnoho argumentu!\n");
        return 1;
    }

    char radek[MAX_DELKA];
    char jedina_shodna[MAX_DELKA];
    bool mnozina_shodnych[256] = {0};
    int pocet_shod = 0;
    char podAdresa[MAX_DELKA];
    int uzNetiskniFound = 0;

    const char *prefix = (argc == 1) ? "" : argv[1];
    size_t delka_argumentu = strlen(prefix);

    while (fgets(radek, MAX_DELKA, stdin) != NULL)
    {

        orez_nl(radek);
        size_t delkaRadku = strlen(radek);
        if (delkaRadku < delka_argumentu)
            continue;
        size_t i = 0;

        while (radek[i] != '\0')
        {

            // if (isspace((unsigned char)radek[i])) continue;

            if (toupper(radek[i]) != toupper(prefix[i]) && delka_argumentu != 0)
            {
                break; // kdyz se znak nerovna break
            }

            if (i == delka_argumentu - 1 || delka_argumentu == 0) // kdyz se argument rovna
            {

                if (radek[i + 1] != '\0' || delkaRadku == 1) // kdyz nejsem na konci adresy
                {
                    kopiruj(jedina_shodna, radek);
                    pocet_shod++;
                    int pomocnyIndex = 0;

                    /*
                     while(isspace(radek[pomocnyIndex])) {
                           pomocnyIndex++;                                  //kdyby bylo v adrese více mezer na zacatku
                       }

                    */

                    int nasledujiciPismeno = toupper(radek[delka_argumentu + pomocnyIndex]);
                    mnozina_shodnych[nasledujiciPismeno] = 1; // pridavam nasledujici pismena
                }

                if (radek[i + 1] == '\0' && delka_argumentu != 0) // kdyz jsem na konci adresy
                {                                                 // toto se provede jen kdyz je jednoznacna shoda

                    kopiruj(podAdresa, radek);
                    pocet_shod++;
                    uzNetiskniFound = 1;
                    printf("Found: %s\n", podAdresa);
                }

                break;
            }

            i++;
        }
    }

    if (pocet_shod == 0)
        printf("Not found\n");

    else if (pocet_shod == 1 && uzNetiskniFound != 1)
    {
        printf("Found: %s\n", jedina_shodna);
    }

    else if (pocet_shod > 1)
        tiskniEnable(mnozina_shodnych);

    return 0;
}

void orez_nl(char *s)
{
    int i = 0;
    while (s[i] != '\0')
    {
        if (s[i] == '\n')
        {
            s[i] = '\0';
            break;
        }
        i++;
    }
}

void tiskniEnable(bool *mnozina_shodnych)
{

    printf("Enable: ");
    for (int i = 0; i < 256; i++)
    {
        if (mnozina_shodnych[i] == 1)
            printf("%c", i);
    }
    printf("\n");
}

void kopiruj(char *cil, const char *zdroj)
{
    int i = 0;
    while (zdroj[i] != '\0')
    {
        cil[i] = toupper(zdroj[i]);
        i++;
    }
    cil[i] = '\0'; // nezapomenout ukončení
}

/*void nasledujiciPismeno(bool *mnozina)
{
}*/