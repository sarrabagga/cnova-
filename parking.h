#ifndef PARKING_H
#define PARKING_H
#include "structures.h"

void init_parking(void);
int affecter_place(Vehicule *v, int type, DateHeure maintenant_dh, long attente);
void entrer_vehicule(Vehicule v);
void promouvoir(int type_libre);
void sortir_vehicule(char *matricule);
void annuler_attente(char *matricule);

#endif
