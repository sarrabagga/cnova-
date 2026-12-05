#ifndef VEHICULE_H
#define VEHICULE_H
#include "structures.h"
int valider_matricule(char *m);
int comparer_matricule(char *a, char *b);
char *nom_type(int type);
char *nom_etat(int etat);
int type_place_requis(Vehicule *v);
void afficher_vehicule(Vehicule *v);
#endif
