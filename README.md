- Gestion intelligente d'un parking
Application console développée en langage C pour gérer un parking intelligent de capacité limitée : véhicules, places, entrées/sorties, file d'attente, tickets, historique et statistiques.

- Description
Le programme permet à l'administrateur d'avoir une vision globale de l'occupation du parking et de suivre son fonctionnement au quotidien. Il garantit une utilisation optimale des places, une gestion cohérente des mouvements des véhicules et évite tout dépassement de capacité : quand le parking (ou une catégorie de places) est plein, le véhicule est placé dans une file d'attente et entre automatiquement dès qu'une place se libère.

- Fonctionnalités
Modules obligatoires
Module	Description
Gestion des véhicules	Enregistrement (matricule, type, électrique, PMR, propriétaire), recherche, liste triée, suppression du registre
Entrées / sorties	Affectation automatique d'une place à l'entrée, libération et ticket à la sortie
Gestion des places	Places normales, handicapées (H) et électriques (E) ; état libre/occupée ; affichage de la grille
File d'attente	Une file par type de place, promotion automatique à la libération d'une place, annulation d'attente
Statistiques	Taux d'occupation, véhicules présents/en attente, durée moyenne, attente moyenne, chiffre d'affaires, place la plus utilisée

Modules complémentaires
1. Module « Places pour personnes handicapées (PMR) »
Besoin / problème : les modules obligatoires traitent toutes les places de la même façon, alors que les personnes à mobilité réduite ont besoin de places réservées et d'un accès prioritaire.
Fonctionnalités :
un nombre fixe de places réservées aux handicapés (NB_PLACES_HANDICAPE) ;
un véhicule déclaré « handicapé » est dirigé vers une place handicapée ;
file d'attente prioritaire dédiée aux handicapés ;
si aucune place handicapée n'est libre, le véhicule peut utiliser une place normale (option PMR_SUR_PLACE_NORMALE) ;
quand une place normale se libère, la file des handicapés est servie en premier ;
tarif réduit (COEF_HANDICAPE).
Structures de données : une pile des places libres et une file d'attente propres à ce type de place.
Sous-programmes : type_place_requis(), affecter_place(), entrer_vehicule(), promouvoir().

2. Module « Véhicules électriques et bornes de recharge »
Besoin / problème : les véhicules électriques ont besoin de places équipées de bornes de recharge, qui ne doivent pas être occupées par des véhicules classiques.
Fonctionnalités :
un nombre fixe de places électriques (NB_PLACES_ELECTRIQUE) ;
un véhicule déclaré « électrique » est dirigé vers une place électrique ;
file d'attente dédiée aux véhicules électriques ;
affectation automatique du premier véhicule en attente quand une borne se libère ;
tarif adapté (COEF_ELECTRIQUE) ;
statistiques spécifiques (électriques présents / en attente).
Structures de données : une pile des places libres et une file d'attente propres à ce type de place.
Sous-programmes : type_place_requis(), affecter_place(), promouvoir(), compter_places(), compter_occupees(), afficher_statistiques().


Fonctionnalités supplémentaires

En plus des deux modules, l'application propose :

un ticket de sortie avec calcul du montant (tarif horaire selon voiture / moto / camion, heure entamée) ;
un historique persistant dans un fichier texte, consultable globalement ou par véhicule ;
une horloge simulée pour tester les durées et les tarifs sans attendre.

- Structures de données utilisées
Structure                        	Utilisation                     	Justification
ABR (arbre binaire de recherche)	Registre des véhicules, trié par matricule	Recherche / insertion / suppression rapides, affichage trié par parcours infixe
Pile (liste chaînée)	Places libres de chaque type	La place libérée est réutilisée immédiatement (accès O(1))
File (liste chaînée)	Véhicules en attente, une file par type de place	Respect de l'ordre d'arrivée (premier arrivé, premier servi)
Tableaux	Places, stationnements en cours, historique	Accès direct par numéro de place

- Organisation du projet
.
├── main.c / menu.c / menu.h             # Programme principal et interface (menu, saisies)
├── structures.c / structures.h          # Types et variables globales
├── vehicule.c / vehicule.h              # Gestion des véhicules, validation du matricule
├── place.c / place.h                    # Gestion des places
├── parking.c / parking.h                # Entrées, sorties, promotion depuis la file
├── abr.c / abr.h                        # Arbre binaire de recherche
├── pile.c / pile.h                      # Pile des places libres
├── file_attente.c / file_attente.h      # Files d'attente
├── tarif.c / tarif.h                    # Tarifs et ticket de sortie
├── historique.c / historique.h          # Historique (fichier)
├── stats.c / stats.h                    # Statistiques
├── dateheure.c / dateheure.h            # Date, heure et durées
└── couleurs.h  




- Compilation et exécution
Avec Dev-C++
Fichier → Nouveau → Projet → Console Application, puis choisir Projet C (et non C++).
Supprimer le main généré, puis Projet → Ajouter au projet et sélectionner tous les fichiers .c et .h.
Compiler et exécuter avec F11 (Compiler & Exécuter).

Avec GCC (ligne de commande)
gcc -Wall -o parking *.c
parking.exe       


 
 
 -Utilisation
Au lancement, le menu suivant s'affiche :
===== GESTION INTELLIGENTE D'UN PARKING =====
 1. Entree d'un vehicule
 2. Sortie d'un vehicule (ticket)
 3. Etat des places
 4. Files d'attente
 5. Liste des vehicules (tri par matricule)
 6. Rechercher un vehicule
 7. Statistiques
 8. Historique des stationnements
 9. Historique d'un vehicule
10. Annuler l'attente d'un vehicule
11. Supprimer un vehicule du registre
12. Avancer l'horloge (pour tester)
 0. Quitter
Format du matricule : 1 à 3 chiffres + TUN + 1 à 4 chiffres, par exemple 123 TUN 4567.

Règles principales

Un véhicule handicapé est dirigé vers une place handicapée, un véhicule électrique vers une place électrique, les autres vers une place normale.
Si aucune place du type requis n'est libre, le véhicule rejoint la file d'attente correspondante.
À la sortie d'un véhicule, la place libérée est attribuée au premier véhicule en attente.
Le tarif est calculé par heure entamée (minimum 1 heure), avec un coefficient réduit pour les véhicules handicapés ou électriques.

- Fichier d'historique
Chaque stationnement terminé est enregistré (une ligne par stationnement) au format :
matricule;place;date_entree;date_sortie;attente_min;montant
123 TUN 4567;5;01/12/2026 08:30;01/12/2026 10:15;0;4.000

Le nom du fichier est défini par FICHIER_HISTORIQUE dans historique.h.

- Équipe
Nom
Sarra Bagga
Malek abene
Eya Atia
