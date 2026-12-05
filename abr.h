#ifndef ABR_H
#define ABR_H
#include "structures.h"
NoeudABR *abr_inserer(NoeudABR *r, Vehicule v);
Vehicule *abr_rechercher(NoeudABR *r, char *matricule);
NoeudABR *abr_supprimer(NoeudABR *r, char *matricule);
void abr_afficher_infixe(NoeudABR *r);
int abr_compter(NoeudABR *r);
void abr_liberer(NoeudABR *r);
#endif
