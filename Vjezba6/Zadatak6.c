#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define MAX_NAZIV 100

struct _artikl;
typedef struct _artikl* PozicijaArtikl;

typedef struct _artikl
{
    char naziv[MAX_NAZIV];
    int kolicina;
    float cijena;
    PozicijaArtikl next;
} artikl;

struct _racun;
typedef struct _racun* PozicijaRacun;

typedef struct _racun
{
    int godina;
    int mjesec;
    int dan;
    PozicijaArtikl artikli;
    PozicijaRacun next;
} racun;

int unos_artikla(PozicijaArtikl P, char* naziv, int kolicina, float cijena);
int unos_racuna(PozicijaRacun P, PozicijaRacun novi_racun);
int procitaj_racun(PozicijaRacun novi_racun, char* ime_datoteke);
int procitaj_datoteke(PozicijaRacun P);
int ispisi_racune(PozicijaRacun P);
int upit(PozicijaRacun P);
int brisi_artikle(PozicijaArtikl P);
int brisi_racune(PozicijaRacun P);


int main()
{
    PozicijaRacun head = NULL;
    int status = 0;

    head = (PozicijaRacun)malloc(sizeof(racun));

    if (head == NULL)
    {
        printf("Greska pri alokaciji memorije\n");
        return -1;
    }

    head->next = NULL;

    if (procitaj_datoteke(head) == -1)
    {
        status = -1;
        goto kraj;
    }

    printf("\nUcitani racuni:\n");
    ispisi_racune(head->next);

    printf("\n");

    if (upit(head->next) == -1)
    {
        status = -1;
        goto kraj;
    }

kraj:

    brisi_racune(head);

    return status;
}

// Sortiranje artikla po nazivu
int unos_artikla(PozicijaArtikl P, char* naziv, int kolicina, float cijena)
{
    PozicijaArtikl q = NULL;

    while (P->next != NULL &&
        strcmp(P->next->naziv, naziv) < 0)
    {
        P = P->next;
    }

    q = (PozicijaArtikl)malloc(sizeof(artikl));

    if (q == NULL)
    {
        printf("Greska pri alokaciji memorije\n");
        return -1;
    }

    strcpy(q->naziv, naziv);
    q->kolicina = kolicina;
    q->cijena = cijena;

    q->next = P->next;
    P->next = q;

    return 0;
}

// Sortirano umetanje racuna po datumu
int unos_racuna(PozicijaRacun P, PozicijaRacun novi_racun)
{
    PozicijaRacun temp = NULL;

    while (P->next != NULL)
    {
        temp = P->next;

        if (temp->godina > novi_racun->godina)
            break;

        if (temp->godina == novi_racun->godina &&
            temp->mjesec > novi_racun->mjesec)
            break;

        if (temp->godina == novi_racun->godina &&
            temp->mjesec == novi_racun->mjesec &&
            temp->dan > novi_racun->dan)
            break;

        P = P->next;
    }

    novi_racun->next = P->next;
    P->next = novi_racun;

    return 0;
}

//Citanje racuna iz datoteke
int procitaj_racun(PozicijaRacun novi_racun, char* ime_datoteke)
{
    FILE* f = NULL;

    char linija[MAX_LINE] = { '\0' };
    char naziv[MAX_NAZIV] = { '\0' };

    int godina = 0;
    int mjesec = 0;
    int dan = 0;
    int kolicina = 0;

    float cijena = 0;

    novi_racun->artikli = NULL;

    f = fopen(ime_datoteke, "r");

    if (f == NULL)
    {
        printf("Datoteka %s se nije mogla otvoriti\n",
            ime_datoteke);
        return -1;
    }

    if (fgets(linija, MAX_LINE, f) == NULL ||
        sscanf(linija, "%d-%d-%d",
            &godina, &mjesec, &dan) != 3)
    {
        printf("Neispravan datum u datoteci %s\n",
            ime_datoteke);

        fclose(f);
        return -1;
    }

    novi_racun->godina = godina;
    novi_racun->mjesec = mjesec;
    novi_racun->dan = dan;

    // Inicijalizacija pomocne liste
    novi_racun->artikli =
        (PozicijaArtikl)malloc(sizeof(artikl));

    if (novi_racun->artikli == NULL)
    {
        printf("Greska pri alokaciji memorije\n");
        fclose(f);
        return -1;
    }

    novi_racun->artikli->next = NULL;

    while (fgets(linija, MAX_LINE, f) != NULL)
    {
        if (sscanf(linija, " %99[^,], %d, %f",
            naziv, &kolicina, &cijena) != 3)
        {
            printf("Neispravan artikl u datoteci %s\n",
                ime_datoteke);

            fclose(f);
            brisi_artikle(novi_racun->artikli);
            novi_racun->artikli = NULL;

            return -1;
        }

        if (unos_artikla(novi_racun->artikli,
            naziv, kolicina, cijena) == -1)
        {
            fclose(f);
            brisi_artikle(novi_racun->artikli);
            novi_racun->artikli = NULL;

            return -1;
        }
    }

    if (ferror(f))
    {
        printf("Greska pri citanju datoteke\n");

        fclose(f);
        brisi_artikle(novi_racun->artikli);
        novi_racun->artikli = NULL;

        return -1;
    }

    fclose(f);

    return 0;
}

// Citanje naziva datoteka iz racuni.txt
int procitaj_datoteke(PozicijaRacun P)
{
    FILE* f = NULL;

    char ime_datoteke[MAX_LINE] = { '\0' };

    PozicijaRacun novi_racun = NULL;

    f = fopen("racuni.txt", "r");

    if (f == NULL)
    {
        printf("Datoteka racuni.txt se nije mogla otvoriti\n");
        return -1;
    }

    while (fscanf(f, "%255s", ime_datoteke) == 1)
    {
        novi_racun =
            (PozicijaRacun)malloc(sizeof(racun));

        if (novi_racun == NULL)
        {
            printf("Greska pri alokaciji memorije\n");
            fclose(f);
            return -1;
        }

        novi_racun->next = NULL;
        novi_racun->artikli = NULL;

        if (procitaj_racun(novi_racun, ime_datoteke) == -1)
        {
            free(novi_racun);
            fclose(f);
            return -1;
        }

        // Umetanje racuna u sortiranu listu
        unos_racuna(P, novi_racun);
    }

    if (ferror(f))
    {
        printf("Greska pri citanju datoteke racuni.txt\n");
        fclose(f);
        return -1;
    }

    fclose(f);

    return 0;
}

// Ispis svih racuna i njihovih artikala
int ispisi_racune(PozicijaRacun P)
{
    PozicijaArtikl temp = NULL;

    while (P != NULL)
    {
        printf("\nDatum: %04d-%02d-%02d\n",
            P->godina, P->mjesec, P->dan);

        temp = P->artikli->next;

        while (temp != NULL)
        {
            printf("%s, %d, %.2f EUR\n",
                temp->naziv,
                temp->kolicina,
                temp->cijena);

            temp = temp->next;
        }

        P = P->next;
    }

    return 0;
}

// Upit za ukupnu kolicinu i potrosnju artikla
// u odredenom vremenskom razdoblju
int upit(PozicijaRacun P)
{
    char naziv[MAX_NAZIV] = { '\0' };

    int poc_godina = 0;
    int poc_mjesec = 0;
    int poc_dan = 0;

    int kraj_godina = 0;
    int kraj_mjesec = 0;
    int kraj_dan = 0;

    int ukupna_kolicina = 0;
    float ukupna_cijena = 0;

    PozicijaArtikl temp = NULL;

    printf("Unesite naziv artikla: ");

    if (scanf(" %99[^\n]", naziv) != 1)
    {
        printf("Neispravan unos\n");
        return -1;
    }

    printf("Unesite pocetni datum (YYYY-MM-DD): ");

    if (scanf("%d-%d-%d", &poc_godina,
        &poc_mjesec, &poc_dan) != 3)
    {
        printf("Neispravan datum\n");
        return -1;
    }

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");

    if (scanf("%d-%d-%d", &kraj_godina,
        &kraj_mjesec, &kraj_dan) != 3)
    {
        printf("Neispravan datum\n");
        return -1;
    }

    // Provjera redoslijeda datuma
    if (poc_godina > kraj_godina ||
        (poc_godina == kraj_godina &&
         poc_mjesec > kraj_mjesec) ||
        (poc_godina == kraj_godina &&
         poc_mjesec == kraj_mjesec &&
         poc_dan > kraj_dan))
    {
        printf("Pocetni datum mora biti prije zavrsnog datuma\n");
        return -1;
    }

    while (P != NULL)
    {
        // Provjera pocetnog datuma
        if (P->godina > poc_godina ||
            (P->godina == poc_godina &&
             P->mjesec > poc_mjesec) ||
            (P->godina == poc_godina &&
             P->mjesec == poc_mjesec &&
             P->dan >= poc_dan))
        {
            // Provjera zavrsnog datuma
            if (P->godina < kraj_godina ||
                (P->godina == kraj_godina &&
                 P->mjesec < kraj_mjesec) ||
                (P->godina == kraj_godina &&
                 P->mjesec == kraj_mjesec &&
                 P->dan <= kraj_dan))
            {
                temp = P->artikli->next;

                while (temp != NULL)
                {
                    if (strcmp(temp->naziv, naziv) == 0)
                    {
                        ukupna_kolicina += temp->kolicina;

                        ukupna_cijena +=
                            temp->kolicina * temp->cijena;
                    }

                    temp = temp->next;
                }
            }
        }

        P = P->next;
    }

    printf("\nArtikl: %s\n", naziv);
    printf("Ukupna kolicina: %d\n", ukupna_kolicina);
    printf("Ukupno potroseno: %.2f EUR\n", ukupna_cijena);

    return 0;
}

// brisanje liste artikala
int brisi_artikle(PozicijaArtikl P)
{
    PozicijaArtikl temp = NULL;

    while (P != NULL)
    {
        temp = P;
        P = P->next;
        free(temp);
    }

    return 0;
}

// brisanje liste racuna i artikala
int brisi_racune(PozicijaRacun P)
{
    PozicijaRacun temp = NULL;

    while (P != NULL)
    {
        temp = P;
        P = P->next;

        brisi_artikle(temp->artikli);

        free(temp);
    }

    return 0;
}
