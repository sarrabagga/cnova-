
#include <stdio.h>
#include <ctype.h>
#include "vehicule.h"
#include "couleurs.h"
int valider_matricule(char *m)
{
    int i = 0, n1 = 0, n2 = 0;

    while (isdigit((unsigned char)m[i])) { i++; n1++; }     
    if (n1 < 1 || n1 > 3) return 0;

    if (m[i] != ' ') return 0;
    i++;
    if (m[i] != 'T' || m[i + 1] != 'U' || m[i + 2] != 'N') return 0;   
    i = i + 3;
    if (m[i] != ' ') return 0;
    i++;

    while (isdigit((unsigned char)m[i])) { i++; n2++; }     
    if (n2 < 1 || n2 > 4) return 0;

    if (m[i] != '\0') return 0;                             
    return 1;
}
int comparer_matricule(char *a, char *b)
{
    int ga = 0, da = 0, gb = 0, db = 0;
    sscanf(a, "%d TUN %d", &ga, &da);      
    sscanf(b, "%d TUN %d", &gb, &db);
    if (ga != gb) return ga - gb;
    return da - db;
}

char *nom_type(int type)
{
    if (type == VOITURE) return "VOITURE";
    if (type == MOTO) return "MOTO";
    return "CAMION";
}

char *nom_etat(int etat)
{
    if (etat == EN_PARKING) return "EN_PARKING";
    if (etat == EN_ATTENTE) return "EN_ATTENTE";
    return "HORS_PARKING";
}
int type_place_requis(Vehicule *v)
{
    if (v->handicape) return HANDICAPE;
    if (v->electrique) return ELECTRIQUE;
    return NORMALE;
}
void afficher_vehicule(Vehicule *v)
{
    char *couleur_etat = VERT;                      
    if (v->etat == EN_ATTENTE) couleur_etat = JAUNE;
    if (v->etat == HORS_PARKING) couleur_etat = GRIS;

    printf("%-14s %-8s electrique:%-3s handicape:%-3s %s%-12s" RESET " %s\n",
           v->matricule, nom_type(v->type),
           v->electrique ? "oui" : "non", v->handicape ? "oui" : "non",
           couleur_etat, nom_etat(v->etat), v->proprietaire);
}
