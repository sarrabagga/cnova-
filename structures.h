#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stddef.h>
#define MAX_PLACES            50   
#define NB_PLACES_HANDICAPE    5   
#define NB_PLACES_ELECTRIQUE   5   
#define MAX_HISTORIQUE      1000  
#define LONG_MAT              16   
#define LONG_NOM              50   
#define FICHIER_HISTORIQUE "historique.txt"
#define PMR_SUR_PLACE_NORMALE  1

#define TARIF_MOTO       1.0
#define TARIF_VOITURE    2.0
#define TARIF_CAMION     4.0
#define COEF_HANDICAPE   0.5      
#define COEF_ELECTRIQUE  1.5       

typedef enum { VOITURE, MOTO, CAMION } TypeVehicule;
typedef enum { EN_PARKING, EN_ATTENTE, HORS_PARKING } EtatVehicule;
typedef enum { DISPONIBLE, OCCUPEE } EtatPlace;
typedef enum { NORMALE, HANDICAPE, ELECTRIQUE } TypePlace;  


typedef struct {
    int jour, mois, annee, heure, minute;
} DateHeure;


typedef struct {
    char matricule[LONG_MAT];      
    TypeVehicule type;
    int electrique;                
    int handicape;                 
    char proprietaire[LONG_NOM];
    EtatVehicule etat;
} Vehicule;

typedef struct NoeudABR {
    Vehicule v;                   
    struct NoeudABR *gauche;       
    struct NoeudABR *droit;        
} NoeudABR;


typedef struct {
    int numero;                    
    EtatPlace etat;                
    TypePlace type;                
    char matricule[LONG_MAT];     
    int nb_utilisations;           
} Place;


typedef struct NoeudPile {
    int numero;
    struct NoeudPile *suivant;
} NoeudPile;

typedef struct {
    NoeudPile *sommet;
    int taille;
} Pile;

typedef struct {
    char matricule[LONG_MAT];
    DateHeure arrivee;             
} ElementFile;

typedef struct NoeudFile {
    ElementFile elt;
    struct NoeudFile *suivant;
} NoeudFile;

typedef struct {
    NoeudFile *tete;               
    NoeudFile *queue;             
    int taille;
} File;

typedef struct {
    char matricule[LONG_MAT];
    int numero_place;
    DateHeure entree;
    DateHeure sortie;
    long duree_attente;            
    double montant;                
} Stationnement;
extern NoeudABR *racine;                    
extern Place places[MAX_PLACES];            
extern Pile piles[3];                       
extern File files[3];                       
extern Stationnement en_cours[MAX_PLACES];  
extern Stationnement historique[MAX_HISTORIQUE]; 
extern int nb_histo;                        
extern long decalage_minutes;              

#endif
