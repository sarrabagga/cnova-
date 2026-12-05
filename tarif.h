#ifndef TARIF_H
#define TARIF_H
#include "structures.h"

double tarif_horaire(Vehicule *v);
double calculer_montant(Vehicule *v, long minutes);
void afficher_ticket(Vehicule *v, Stationnement *s);

#endif
