#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_attente.h"
#include "dateheure.h"
#include "couleurs.h"

void file_init(File *f)
{
    f->tete = NULL;
    f->queue = NULL;
    f->taille = 0;
}
int enfiler(File *f, char *matricule, DateHeure arrivee)
{
    NoeudFile *n = malloc(sizeof(NoeudFile));
    if (n == NULL) return 0;
    strcpy(n->elt.matricule, matricule);
    n->elt.arrivee = arrivee;
    n->suivant = NULL;
    if (f->queue == NULL)
        f->tete = n;                  
    else
        f->queue->suivant = n;       
    f->queue = n;
    f->taille++;
    return 1;
}
int defiler(File *f, ElementFile *e)
{
    if (f->tete == NULL) return 0;
    NoeudFile *n = f->tete;
    *e = n->elt;
    f->tete = n->suivant;
    if (f->tete == NULL) f->queue = NULL;  
    free(n);
    f->taille--;
    return 1;
}
int retirer_de_file(File *f, char *matricule)
{
    NoeudFile *precedent = NULL;
    NoeudFile *courant = f->tete;
    while (courant != NULL && strcmp(courant->elt.matricule, matricule) != 0) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) return 0;               
    if (precedent == NULL) f->tete = courant->suivant;
    else precedent->suivant = courant->suivant;
    if (courant == f->queue) f->queue = precedent;
    free(courant);
    f->taille--;
    return 1;
}

void file_vider(File *f)
{
    ElementFile e;
    while (defiler(f, &e)) { }
}
void afficher_file(File *f, char *nom)
{
    DateHeure now = maintenant();
    int position = 1;
    printf("\n" CYAN "%s" RESET " : %d en attente\n", nom, f->taille);
    if (f->tete == NULL) {
        printf(GRIS "   (file vide)" RESET "\n");
        return;
    }
    for (NoeudFile *n = f->tete; n != NULL; n = n->suivant) {
        char date[20];
        long attente = duree_minutes(n->elt.arrivee, now);
        if (attente < 0) attente = 0;
        dh_texte(n->elt.arrivee, date);
        printf("   " JAUNE "%d." RESET " %-13s arrive le %s, attente : %ld min\n",
               position, n->elt.matricule, date, attente);
        position++;
    }
}
