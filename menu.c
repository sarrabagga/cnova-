#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "menu.h"
#include "vehicule.h"
#include "abr.h"
#include "place.h"
#include "file_attente.h"
#include "parking.h"
#include "historique.h"
#include "stats.h"
#include "dateheure.h"
#include "couleurs.h"

void afficher_menu(void)
{
    char date[20];
    double taux = 100.0 * total_occupees() / MAX_PLACES;
    char *couleur_taux = VERT;                   
    if (taux >= 85) couleur_taux = ROUGE;
    else if (taux >= 60) couleur_taux = JAUNE;
    dh_texte(maintenant(), date);

    printf("\n" CYAN "===== GESTION INTELLIGENTE D'UN PARKING =====" RESET "\n");
    printf("Date et heure : %s    Places occupees : %s%d/%d" RESET "\n",
           date, couleur_taux, total_occupees(), MAX_PLACES);
    printf(CYAN "---------------------------------------------" RESET "\n");
    printf(JAUNE " 1." RESET " Entree d'un vehicule\n");
    printf(JAUNE " 2." RESET " Sortie d'un vehicule (ticket)\n");
    printf(JAUNE " 3." RESET " Etat des places\n");
    printf(JAUNE " 4." RESET " Files d'attente\n");
    printf(JAUNE " 5." RESET " Liste des vehicules (tri par matricule)\n");
    printf(JAUNE " 6." RESET " Rechercher un vehicule\n");
    printf(JAUNE " 7." RESET " Statistiques\n");
    printf(JAUNE " 8." RESET " Historique des stationnements\n");
    printf(JAUNE " 9." RESET " Historique d'un vehicule\n");
    printf(JAUNE "10." RESET " Annuler l'attente d'un vehicule\n");
    printf(JAUNE "11." RESET " Supprimer un vehicule du registre\n");
    printf(JAUNE "12." RESET " Avancer l'horloge (pour tester)\n");
    printf(ROUGE " 0." RESET " Quitter\n");
    printf(CYAN "---------------------------------------------" RESET "\n");
}
void lire_ligne(char *message, char *ligne, int taille)
{
    printf("%s", message);
    if (fgets(ligne, taille, stdin) == NULL)     
        exit(0);
    ligne[strcspn(ligne, "\n")] = '\0';          
}
int lire_entier(char *message, int min, int max)
{
    char ligne[100];
    int n;
    while (1) {
        lire_ligne(message, ligne, sizeof ligne);
        if (sscanf(ligne, "%d", &n) == 1 && n >= min && n <= max)
            return n;
        printf(ROUGE "Erreur : entrez un nombre entre %d et %d." RESET "\n", min, max);
    }
}
int lire_oui_non(char *message)
{
    char ligne[100];
    while (1) {
        lire_ligne(message, ligne, sizeof ligne);
        if (ligne[0] == 'o' || ligne[0] == 'O') return 1;
        if (ligne[0] == 'n' || ligne[0] == 'N') return 0;
        printf(ROUGE "Erreur : repondez o (oui) ou n (non)." RESET "\n");
    }
}
int saisir_matricule(char *matricule)
{
    char ligne[100];
    while (1) {
        lire_ligne("Matricule (ex : 123 TUN 4567, Entree = annuler) : ", ligne, sizeof ligne);
        if (ligne[0] == '\0') return 0;
        for (int i = 0; ligne[i] != '\0'; i++)       
            ligne[i] = toupper((unsigned char)ligne[i]);
        if (valider_matricule(ligne)) {
            strcpy(matricule, ligne);
            return 1;
        }
        printf(ROUGE "Erreur : format invalide (1 a 3 chiffres, TUN, 1 a 4 chiffres)." RESET "\n");
    }
}
int saisir_vehicule(Vehicule *v)
{
    char nom[100];

    if (!saisir_matricule(v->matricule)) return 0;

    printf("Type : 1) Voiture  2) Moto  3) Camion\n");
    v->type = (TypeVehicule)(lire_entier("Votre choix : ", 1, 3) - 1);
    v->electrique = lire_oui_non("Vehicule electrique ? (o/n) : ");
    v->handicape = lire_oui_non("Personne a mobilite reduite ? (o/n) : ");
    do {
        lire_ligne("Proprietaire : ", nom, sizeof nom);
    } while (nom[0] == '\0');
    strncpy(v->proprietaire, nom, LONG_NOM - 1);
    v->proprietaire[LONG_NOM - 1] = '\0';
    v->etat = HORS_PARKING;
    return 1;
}
void action_entree(void)
{
    Vehicule v;
    printf("\n" CYAN "--- ENTREE D'UN VEHICULE ---" RESET "\n");
    if (saisir_vehicule(&v))
        entrer_vehicule(v);
    else
        printf("Operation annulee.\n");
}

void action_sortie(void)
{
    char mat[LONG_MAT];
    printf("\n" CYAN "--- SORTIE D'UN VEHICULE ---" RESET "\n");
    if (saisir_matricule(mat))
        sortir_vehicule(mat);
    else
        printf("Operation annulee.\n");
}

void action_places(void)
{
    printf("\n" CYAN "--- ETAT DES PLACES ---" RESET "\n");
    afficher_places();
}

void action_files(void)
{
    printf("\n" CYAN "--- FILES D'ATTENTE ---" RESET "\n");
    afficher_file(&files[HANDICAPE], "File des handicapes (prioritaire)");
    afficher_file(&files[ELECTRIQUE], "File des electriques");
    afficher_file(&files[NORMALE], "File normale");
}

void action_registre(void)
{
    printf("\n" CYAN "--- LISTE DES VEHICULES (tri par matricule) ---" RESET "\n");
    if (racine == NULL)
        printf("Aucun vehicule enregistre.\n");
    else {
        abr_afficher_infixe(racine);
        printf("Total : %d vehicule(s)\n", abr_compter(racine));
    }
}

void action_recherche(void)
{
    char mat[LONG_MAT];
    printf("\n" CYAN "--- RECHERCHE D'UN VEHICULE ---" RESET "\n");
    if (!saisir_matricule(mat)) {
        printf("Operation annulee.\n");
        return;
    }
    Vehicule *v = abr_rechercher(racine, mat);
    if (v == NULL) {
        printf("Aucun vehicule avec ce matricule.\n");
        return;
    }
    afficher_vehicule(v);
    if (v->etat == EN_PARKING)
        printf("Il est a la place %d.\n", trouver_place(v->matricule));
}

void action_statistiques(void)
{
    afficher_statistiques();
}

void action_historique(void)
{
    printf("\n" CYAN "--- HISTORIQUE DES STATIONNEMENTS ---" RESET "\n");
    if (afficher_historique(NULL) == 0)
        printf("L'historique est vide.\n");
}

void action_historique_vehicule(void)
{
    char mat[LONG_MAT];
    printf("\n" CYAN "--- HISTORIQUE D'UN VEHICULE ---" RESET "\n");
    if (!saisir_matricule(mat)) {
        printf("Operation annulee.\n");
        return;
    }
    if (afficher_historique(mat) == 0)
        printf("Aucun stationnement termine pour ce vehicule.\n");
}

void action_annuler_attente(void)
{
    char mat[LONG_MAT];
    printf("\n" CYAN "--- ANNULER L'ATTENTE ---" RESET "\n");
    if (saisir_matricule(mat))
        annuler_attente(mat);
    else
        printf("Operation annulee.\n");
}

void action_supprimer_registre(void)
{
    char mat[LONG_MAT];
    printf("\n" CYAN "--- SUPPRIMER DU REGISTRE ---" RESET "\n");
    if (!saisir_matricule(mat)) {
        printf("Operation annulee.\n");
        return;
    }
    Vehicule *v = abr_rechercher(racine, mat);
    if (v != NULL && v->etat == HORS_PARKING) {
        racine = abr_supprimer(racine, mat);
        printf(VERT "Vehicule supprime du registre." RESET "\n");
    } else {
        printf(ROUGE "Impossible : vehicule inconnu, ou encore dans le parking / en attente." RESET "\n");
    }
}
void action_horloge(void)
{
    char date[20];
    printf("\n" CYAN "--- AVANCER L'HORLOGE ---" RESET "\n");
    int minutes = lire_entier("Nombre de minutes a ajouter (1 a 100000) : ", 1, 100000);
    decalage_minutes = decalage_minutes + minutes;
    dh_texte(maintenant(), date);
    printf("Nouvelle heure : " VERT "%s" RESET "\n", date);
}
