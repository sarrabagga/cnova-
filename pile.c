#include <stdlib.h>
#include "pile.h"

void pile_init(Pile *p)
{
    p->sommet = NULL;
    p->taille = 0;
}

int empiler(Pile *p, int numero)
{
    NoeudPile *n = malloc(sizeof(NoeudPile));
    if (n == NULL) return 0;
    n->numero = numero;
    n->suivant = p->sommet;       
    p->sommet = n;                 
    p->taille++;
    return 1;
}


int depiler(Pile *p)
{
    if (p->sommet == NULL) return 0;
    NoeudPile *n = p->sommet;
    int numero = n->numero;
    p->sommet = n->suivant;       
    free(n);
    p->taille--;
    return numero;
}

void pile_vider(Pile *p)
{
    while (depiler(p) != 0) { }
}
