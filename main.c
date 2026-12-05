#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "parking.h"
#include "historique.h"
#include "place.h"
#include "pile.h"
#include "file_attente.h"
#include "abr.h"
#include "menu.h"
#include "couleurs.h"

int main(void)
{
    void afficher_banniere()
    int choix;

    system("");                                       
    init_parking();                                  
    int nb = historique_charger();                    
    printf("%d stationnement(s) lu(s) dans %s.\n", nb, FICHIER_HISTORIQUE);

    do {
        afficher_menu();
        choix = lire_entier("Votre choix : ", 0, 12);

        switch (choix) {
            case 1:  action_entree();             break;
            case 2:  action_sortie();             break;
            case 3:  action_places();             break;
            case 4:  action_files();              break;
            case 5:  action_registre();           break;
            case 6:  action_recherche();          break;
            case 7:  action_statistiques();       break;
            case 8:  action_historique();         break;
            case 9:  action_historique_vehicule();break;
            case 10: action_annuler_attente();    break;
            case 11: action_supprimer_registre(); break;
            case 12: action_horloge();            break;
        }
    } while (choix != 0);
    abr_liberer(racine);
    for (int t = 0; t < 3; t++) {
        pile_vider(&piles[t]);
        file_vider(&files[t]);
    }
    printf(CYAN "Au revoir." RESET "\n");
    return 0;
}
