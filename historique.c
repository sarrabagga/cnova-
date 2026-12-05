#include <stdio.h>
#include "historique.h"
#include "vehicule.h"
#include "dateheure.h"
#include "couleurs.h"
int historique_ajouter(Stationnement s)
{
    if (nb_histo < MAX_HISTORIQUE) {
        historique[nb_histo] = s;
        nb_histo++;
    }

    FILE *f = fopen(FICHIER_HISTORIQUE, "w");       
    if (f == NULL) return 0;
    fprintf(f, "%s;%d;%02d/%02d/%04d %02d:%02d;%02d/%02d/%04d %02d:%02d;%ld;%.3f\n",
            s.matricule, s.numero_place,
            s.entree.jour, s.entree.mois, s.entree.annee, s.entree.heure, s.entree.minute,
            s.sortie.jour, s.sortie.mois, s.sortie.annee, s.sortie.heure, s.sortie.minute,
            s.duree_attente, s.montant);
    fclose(f);
    return 1;
}

int historique_charger(void)
{
    FILE *f = fopen(FICHIER_HISTORIQUE, "r");      
    char ligne[256];
    int nb = 0;

    if (f == NULL) return 0;                       
    while (fgets(ligne, sizeof ligne, f) != NULL && nb_histo < MAX_HISTORIQUE) {
        Stationnement s;
        int lus = sscanf(ligne, "%15[^;];%d;%d/%d/%d %d:%d;%d/%d/%d %d:%d;%ld;%lf",
                         s.matricule, &s.numero_place,
                         &s.entree.jour, &s.entree.mois, &s.entree.annee,
                         &s.entree.heure, &s.entree.minute,
                         &s.sortie.jour, &s.sortie.mois, &s.sortie.annee,
                         &s.sortie.heure, &s.sortie.minute,
                         &s.duree_attente, &s.montant);
        if (lus == 14) {                            
            historique[nb_histo] = s;
            nb_histo++;
            nb++;
            if (s.numero_place >= 1 && s.numero_place <= MAX_PLACES)
                places[s.numero_place - 1].nb_utilisations++;
        }
    }
    fclose(f);
    return nb;
}
int afficher_historique(char *matricule)
{
    int n = 0;
    double total = 0;

    for (int i = 0; i < nb_histo; i++) {
        Stationnement *s = &historique[i];
        char entree[20], sortie[20];

        if (matricule != NULL && comparer_matricule(s->matricule, matricule) != 0)
            continue;
        dh_texte(s->entree, entree);
        dh_texte(s->sortie, sortie);
        printf("%-13s place %-2d  %s -> %s  duree %ld min, attente %ld min, montant " VERT "%.3f TND" RESET "\n",
               s->matricule, s->numero_place, entree, sortie,
               duree_minutes(s->entree, s->sortie), s->duree_attente, s->montant);
        total = total + s->montant;
        n++;
    }
    if (n > 0) printf("\n%d stationnement(s), total facture : " VERT "%.3f TND" RESET "\n", n, total);
    return n;
}
