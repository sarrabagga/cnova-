#ifndef PLACE_H
#define PLACE_H
#include "structures.h"

void init_places(void);
int compter_places(int type);
int compter_occupees(int type);
int total_occupees(void);
int trouver_place(char *matricule);
char lettre_type(int type);
char *nom_type_place(int type);
void afficher_places(void);

#endif
