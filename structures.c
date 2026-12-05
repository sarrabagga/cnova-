#include "structures.h"

NoeudABR *racine = NULL;
Place places[MAX_PLACES];
Pile piles[3];
File files[3];
Stationnement en_cours[MAX_PLACES];
Stationnement historique[MAX_HISTORIQUE];
int nb_histo = 0;
long decalage_minutes = 0;
