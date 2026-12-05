#include <stdio.h>
#include <string.h>
#include "place.h"
#include "couleurs.h"

void init_places(void)
{
    for (int i = 0; i < MAX_PLACES; i++) {
        places[i].numero = i + 1;
        places[i].etat = DISPONIBLE;
        places[i].matricule[0] = '\0';
        places[i].nb_utilisations = 0;
        if (i < NB_PLACES_HANDICAPE)
            places[i].type = HANDICAPE;
        else if (i < NB_PLACES_HANDICAPE + NB_PLACES_ELECTRIQUE)
            places[i].type = ELECTRIQUE;
        else
            places[i].type = NORMALE;
    }
}
int compter_places(int type)
{
    int n = 0;
    for (int i = 0; i < MAX_PLACES; i++)
        if ((int)places[i].type == type) n++;
    return n;
}
int compter_occupees(int type)
{
    int n = 0;
    for (int i = 0; i < MAX_PLACES; i++)
        if ((int)places[i].type == type && places[i].etat == OCCUPEE) n++;
    return n;
}

int total_occupees(void)
{
    return compter_occupees(NORMALE) + compter_occupees(HANDICAPE) + compter_occupees(ELECTRIQUE);
}
int trouver_place(char *matricule)
{
    for (int i = 0; i < MAX_PLACES; i++)
        if (places[i].etat == OCCUPEE && strcmp(places[i].matricule, matricule) == 0)
            return places[i].numero;
    return 0;
}

char lettre_type(int type)
{
    if (type == HANDICAPE) return 'H';
    if (type == ELECTRIQUE) return 'E';
    return 'N';
}

char *nom_type_place(int type)
{
    if (type == HANDICAPE) return "HANDICAPE";
    if (type == ELECTRIQUE) return "ELECTRIQUE";
    return "NORMALE";
}
void afficher_places(void)
{
    printf("Legende : " VERT "libre" RESET "   " ROUGE "occupee" RESET
           "   (N = normale, H = handicape, E = electrique)\n\n");
    for (int i = 0; i < MAX_PLACES; i++) {
        printf("%02d%c:", places[i].numero, lettre_type(places[i].type));
        if (places[i].etat == OCCUPEE)
            printf(ROUGE "%-14s" RESET, places[i].matricule);
        else
            printf(VERT "%-14s" RESET, "libre");
        if ((i + 1) % 4 == 0) printf("\n");
        else printf(" ");
    }
    printf("\n\nPlaces occupees : %d / %d\n", total_occupees(), MAX_PLACES);
}
