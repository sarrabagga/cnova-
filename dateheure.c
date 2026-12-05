#include <stdio.h>
#include <time.h>
#include "dateheure.h"
DateHeure maintenant(void)
{
    time_t t = time(NULL);
    t = t + decalage_minutes * 60;
    struct tm *lt = localtime(&t);
    DateHeure d;
    d.jour = lt->tm_mday;
    d.mois = lt->tm_mon + 1;
    d.annee = lt->tm_year + 1900;
    d.heure = lt->tm_hour;
    d.minute = lt->tm_min;
    return d;
}

int bissextile(int annee)
{
    return (annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0;
}
long en_minutes(DateHeure d)
{
    int jours_mois[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    long jours = 0;
    for (int a = 1970; a < d.annee; a++)
        jours += bissextile(a) ? 366 : 365;
    for (int m = 1; m < d.mois; m++) {
        jours += jours_mois[m - 1];
        if (m == 2 && bissextile(d.annee)) jours++;
    }
    jours += d.jour - 1;
    return jours * 1440 + d.heure * 60 + d.minute;
}
int comparer_dh(DateHeure a, DateHeure b)
{
    long x = en_minutes(a), y = en_minutes(b);
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
long duree_minutes(DateHeure debut, DateHeure fin)
{
    return en_minutes(fin) - en_minutes(debut);
}
void dh_texte(DateHeure d, char *texte)
{
    sprintf(texte, "%02d/%02d/%04d %02d:%02d", d.jour, d.mois, d.annee, d.heure, d.minute);
}
