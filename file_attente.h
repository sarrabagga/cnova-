#ifndef FILE_ATTENTE_H
#define FILE_ATTENTE_H
#include "structures.h"
void file_init(File *f);
int enfiler(File *f, char *matricule, DateHeure arrivee);
int defiler(File *f, ElementFile *e);
int retirer_de_file(File *f, char *matricule);
void file_vider(File *f);
void afficher_file(File *f, char *nom);
#endif
