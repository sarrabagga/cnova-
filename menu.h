#ifndef MENU_H
#define MENU_H
#include "structures.h"
void afficher_menu(void);
int lire_entier(char *message, int min, int max);
void action_entree(void);
void action_sortie(void);
void action_places(void);
void action_files(void);
void action_registre(void);
void action_recherche(void);
void action_statistiques(void);
void action_historique(void);
void action_historique_vehicule(void);
void action_annuler_attente(void);
void action_supprimer_registre(void);
void action_horloge(void);

#endif
