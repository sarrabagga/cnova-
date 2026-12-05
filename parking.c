#include <stdio.h>
#include <string.h>
#include "parking.h"
#include "abr.h"
#include "place.h"
#include "pile.h"
#include "file_attente.h"
#include "historique.h"
#include "tarif.h"
#include "vehicule.h"
#include "dateheure.h"
#include "couleurs.h"
void init_parking(void)
{
    init_places();
    for (int t = 0; t < 3; t++) {
        pile_init(&piles[t]);
        file_init(&files[t]);
    }
    for (int i = MAX_PLACES; i >= 1; i--)
        empiler(&piles[places[i - 1].type], i);
}

int affecter_place(Vehicule *v, int type, DateHeure maintenant_dh, long attente)
{
    int num = depiler(&piles[type]);
    if (num == 0) return 0;                          
    places[num - 1].etat = OCCUPEE;
    strcpy(places[num - 1].matricule, v->matricule);
    places[num - 1].nb_utilisations++;
    strcpy(en_cours[num - 1].matricule, v->matricule);
    en_cours[num - 1].numero_place = num;
    en_cours[num - 1].entree = maintenant_dh;
    en_cours[num - 1].duree_attente = attente;
    en_cours[num - 1].montant = 0;

    v->etat = EN_PARKING;
    return num;
}
void entrer_vehicule(Vehicule v)
{
    Vehicule *p = abr_rechercher(racine, v.matricule);
    if (p != NULL && p->etat != HORS_PARKING) {
        printf(ROUGE "Erreur : ce vehicule est deja dans le parking ou en attente." RESET "\n");
        return;
    }
    if (p != NULL) {
        *p = v;                                      
    } else {
        racine = abr_inserer(racine, v);
        p = abr_rechercher(racine, v.matricule);
        if (p == NULL) {
            printf(ROUGE "Erreur : memoire insuffisante." RESET "\n");
            return;
        }
    }
    DateHeure now = maintenant();
    int type = type_place_requis(p);
    int num = affecter_place(p, type, now, 0);
    if (num == 0 && type == HANDICAPE && PMR_SUR_PLACE_NORMALE == 1)
        num = affecter_place(p, NORMALE, now, 0);    

    if (num > 0) {
        printf(VERT "Vehicule %s : place %d (%s)." RESET "\n", p->matricule, num,
               nom_type_place(places[num - 1].type));
        return;
    }
    if (!enfiler(&files[type], p->matricule, now)) {
        printf(ROUGE "Erreur : memoire insuffisante." RESET "\n");
        return;
    }
    p->etat = EN_ATTENTE;
    printf(JAUNE "Plus de place pour ce type : %s est en file d'attente (position %d)." RESET "\n",
           p->matricule, files[type].taille);
}
void promouvoir(int type_libre)
{
    int ordre[2];                     
    int n = 0;
    if (type_libre == NORMALE && PMR_SUR_PLACE_NORMALE == 1)
        ordre[n++] = HANDICAPE;
    ordre[n++] = type_libre;

    DateHeure now = maintenant();
    for (int i = 0; i < n; i++) {
        ElementFile e;
        while (defiler(&files[ordre[i]], &e)) {      
            Vehicule *v = abr_rechercher(racine, e.matricule);
            if (v == NULL || v->etat != EN_ATTENTE) continue;
            long attente = duree_minutes(e.arrivee, now);
            if (attente < 0) attente = 0;
            int num = affecter_place(v, type_libre, now, attente);
            if (num == 0) continue;
            printf(CYAN ">> %s sort de la file et entre : place %d (attente : %ld min)." RESET "\n",
                   v->matricule, num, attente);
            return;
        }
    }
    printf(GRIS "Aucun vehicule en attente pour cette place." RESET "\n");
}

void sortir_vehicule(char *matricule)
{
    Vehicule *v = abr_rechercher(racine, matricule);
    if (v == NULL) {
        printf(ROUGE "Erreur : vehicule inconnu." RESET "\n");
        return;
    }
    if (v->etat == EN_ATTENTE) {
        printf(JAUNE "Ce vehicule est en file d'attente (option 10 pour annuler l'attente)." RESET "\n");
        return;
    }
    if (v->etat == HORS_PARKING) {
        printf(ROUGE "Ce vehicule n'est pas dans le parking." RESET "\n");
        return;
    }
    int num = trouver_place(v->matricule);
    if (num == 0) {
        printf(ROUGE "Erreur : place introuvable." RESET "\n");
        return;
    }

    Stationnement s = en_cours[num - 1];
    s.sortie = maintenant();
    s.montant = calculer_montant(v, duree_minutes(s.entree, s.sortie));
    if (!historique_ajouter(s))
        printf(JAUNE "Attention : impossible d'ecrire dans le fichier historique." RESET "\n");
    afficher_ticket(v, &s);
    int type = places[num - 1].type;
    places[num - 1].etat = DISPONIBLE;
    places[num - 1].matricule[0] = '\0';
    empiler(&piles[type], num);
    v->etat = HORS_PARKING;
    promouvoir(type);
}
void annuler_attente(char *matricule)
{
    Vehicule *v = abr_rechercher(racine, matricule);
    if (v == NULL || v->etat != EN_ATTENTE) {
        printf(ROUGE "Ce vehicule n'est pas en file d'attente." RESET "\n");
        return;
    }
    for (int t = 0; t < 3; t++)
        if (retirer_de_file(&files[t], v->matricule)) break;
    v->etat = HORS_PARKING;
    printf(VERT "Le vehicule %s a ete retire de la file d'attente." RESET "\n", v->matricule);
}
