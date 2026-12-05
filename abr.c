#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "abr.h"
#include "vehicule.h"
NoeudABR *abr_inserer(NoeudABR *r, Vehicule v)
{
    if (r == NULL) {                                
        NoeudABR *n = malloc(sizeof(NoeudABR));
        if (n == NULL) return NULL;
        n->v = v;
        n->gauche = NULL;
        n->droit = NULL;
        return n;
    }
    if (comparer_matricule(v.matricule, r->v.matricule) < 0)
        r->gauche = abr_inserer(r->gauche, v);        
    else
        r->droit = abr_inserer(r->droit, v);         
    return r;
}
Vehicule *abr_rechercher(NoeudABR *r, char *matricule)
{
    while (r != NULL) {
        int c = comparer_matricule(matricule, r->v.matricule);
        if (c == 0) return &r->v;
        if (c < 0) r = r->gauche;
        else r = r->droit;
    }
    return NULL;
}
NoeudABR *abr_supprimer(NoeudABR *r, char *matricule)
{
    if (r == NULL) return NULL;

    int c = comparer_matricule(matricule, r->v.matricule);
    if (c < 0) {
        r->gauche = abr_supprimer(r->gauche, matricule);
    } else if (c > 0) {
        r->droit = abr_supprimer(r->droit, matricule);
    } else {                                          
        if (r->gauche == NULL) {                      
            NoeudABR *t = r->droit;
            free(r);
            return t;
        }
        if (r->droit == NULL) {                      
            NoeudABR *t = r->gauche;
            free(r);
            return t;
        }
        NoeudABR *min = r->droit;
        while (min->gauche != NULL) min = min->gauche;
        char cle[LONG_MAT];
        strcpy(cle, min->v.matricule);
        r->v = min->v;
        r->droit = abr_supprimer(r->droit, cle);
    }
    return r;
}
void abr_afficher_infixe(NoeudABR *r)
{
    if (r == NULL) return;
    abr_afficher_infixe(r->gauche);
    afficher_vehicule(&r->v);
    abr_afficher_infixe(r->droit);
}

int abr_compter(NoeudABR *r)
{
    if (r == NULL) return 0;
    return 1 + abr_compter(r->gauche) + abr_compter(r->droit);
}

void abr_liberer(NoeudABR *r)
{
    if (r == NULL) return;
    abr_liberer(r->gauche);
    abr_liberer(r->droit);
    free(r);
}
