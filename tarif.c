#include <stdio.h>
#include "tarif.h"
#include "vehicule.h"
#include "dateheure.h"
#include "couleurs.h"

double tarif_horaire(Vehicule *v)
{
    double t;
    if (v->type == MOTO) t = TARIF_MOTO;
    else if (v->type == CAMION) t = TARIF_CAMION;
    else t = TARIF_VOITURE;

    if (v->handicape) t = t * COEF_HANDICAPE;
    else if (v->electrique) t = t * COEF_ELECTRIQUE;
    return t;
}

double calculer_montant(Vehicule *v, long minutes)
{
    if (minutes < 0) minutes = 0;
    long heures = (minutes + 59) / 60;       
    if (heures < 1) heures = 1;
    return heures * tarif_horaire(v);
}
void afficher_ticket(Vehicule *v, Stationnement *s)
{
    char entree[20], sortie[20];
    long duree = duree_minutes(s->entree, s->sortie);
    if (duree < 0) duree = 0;
    dh_texte(s->entree, entree);
    dh_texte(s->sortie, sortie);

    printf("\n" JAUNE "========== TICKET DE SORTIE ==========" RESET "\n");
    printf("Matricule    : %s\n", v->matricule);
    printf("Type         : %s\n", nom_type(v->type));
    printf("Electrique   : %s\n", v->electrique ? "oui" : "non");
    printf("Handicape    : %s\n", v->handicape ? "oui" : "non");
    printf("Proprietaire : %s\n", v->proprietaire);
    printf("Place        : %d\n", s->numero_place);
    printf("Entree       : %s\n", entree);
    printf("Sortie       : %s\n", sortie);
    printf("Duree        : %ld h %ld min\n", duree / 60, duree % 60);
    printf("Attente file : %ld min\n", s->duree_attente);
    printf("Tarif horaire: %.3f TND\n", tarif_horaire(v));
    printf(JAUNE "--------------------------------------" RESET "\n");
    printf(VERT "MONTANT A PAYER : %.3f TND" RESET "\n", s->montant);
    printf(JAUNE "======================================" RESET "\n");
}
