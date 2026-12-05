#include <stdio.h>
#include "stats.h"
#include "place.h"
#include "vehicule.h"
#include "abr.h"
#include "dateheure.h"
#include "couleurs.h"

void afficher_statistiques(void)
{
    int i;
	printf("\n" CYAN "--- Occupation des places ---" RESET "\n");
    double taux = 100.0 * total_occupees() / MAX_PLACES;
    char *couleur_taux = VERT;                   
    if (taux >= 85) couleur_taux = ROUGE;
    else if (taux >= 60) couleur_taux = JAUNE;
    printf("Taux d'occupation global : %s%.1f %%" RESET " (%d/%d)\n",
           couleur_taux, taux, total_occupees(), MAX_PLACES);
    for (int t = 0; t < 3; t++)
        printf("  Places %-10s : %d/%d occupees, %d en file d'attente\n",nom_type_place(t), compter_occupees(t), compter_places(t), files[t].taille);
        
    int presents[3] = {0, 0, 0}, attente[3] = {0, 0, 0};     
    int pres_elec = 0, pres_pmr = 0, att_elec = 0, att_pmr = 0;

    for (i = 0; i < MAX_PLACES; i++) {                        
        if (places[i].etat != OCCUPEE) continue;
        Vehicule *v = abr_rechercher(racine, places[i].matricule);
        if (v == NULL) continue;
        presents[v->type]++;
        if (v->electrique) pres_elec++;
        if (v->handicape) pres_pmr++;
    }
    for (int t = 0; t < 3; t++) {                              
        for (NoeudFile *n = files[t].tete; n != NULL; n = n->suivant) {
            Vehicule *v = abr_rechercher(racine, n->elt.matricule);
            if (v == NULL) continue;
            attente[v->type]++;
            if (v->electrique) att_elec++;
            if (v->handicape) att_pmr++;
        }
    }
    printf("\n" CYAN "--- Vehicules presents / en attente ---" RESET "\n");
    for (int t = 0; t < 3; t++)
        printf("  %-12s : %d present(s), %d en attente\n", nom_type(t), presents[t], attente[t]);
    printf("  %-12s : %d present(s), %d en attente\n", "Electriques", pres_elec, att_elec);
    printf("  %-12s : %d present(s), %d en attente\n", "Handicapes", pres_pmr, att_pmr);

    /* ---------- 3) statistiques calculees avec l'historique ---------- */
    double somme_duree = 0, somme_attente = 0, chiffre_affaires = 0;
    for (i = 0; i < nb_histo; i++) {
        somme_duree = somme_duree + duree_minutes(historique[i].entree, historique[i].sortie);
        somme_attente = somme_attente + historique[i].duree_attente;
        chiffre_affaires = chiffre_affaires + historique[i].montant;
    }
    printf("\n" CYAN "--- Stationnements termines : %d ---" RESET "\n", nb_histo);
    if (nb_histo > 0) {
        printf("  Duree moyenne de stationnement : %.1f min\n", somme_duree / nb_histo);
        printf("  Temps d'attente moyen          : %.1f min\n", somme_attente / nb_histo);
    }
    printf("  Chiffre d'affaires total       : " VERT "%.3f TND" RESET "\n", chiffre_affaires);

    int meilleure = 0, max = 0;
    for (i = 0; i < MAX_PLACES; i++)
        if (places[i].nb_utilisations > max) {
            max = places[i].nb_utilisations;
            meilleure = places[i].numero;
        }
    if (meilleure > 0)
        printf("  Place la plus utilisee         : %d (%d fois)\n", meilleure, max);
    else
        printf("  Place la plus utilisee         : aucune\n");
}
