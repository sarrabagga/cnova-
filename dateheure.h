#ifndef DATEHEURE_H
#define DATEHEURE_H
#include "structures.h"
DateHeure maintenant(void);
int comparer_dh(DateHeure a, DateHeure b);
long duree_minutes(DateHeure debut, DateHeure fin);
void dh_texte(DateHeure d, char *texte);
#endif
