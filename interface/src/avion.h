#ifndef AVION_H_
#define AVION_H_
#define FICHIER_AVIONS        "avions.txt"
#define FICHIER_AFFECTATIONS  "affectations.txt"

#define ID_MAX       20     
#define MODELE_MAX   50
#define DATE_MAX     15
#define CRENEAU_MAX  20     

#define AVION_OPERATIONNEL  0
#define AVION_MAINTENANCE   1
#define FILTRE_TOUS        -1   

#define AV_OK                  1
#define AV_ERR_ID_INVALIDE    -1   
#define AV_ERR_EXISTE         -2   
#define AV_ERR_INTROUVABLE    -3   
#define AV_ERR_MODELE         -4
#define AV_ERR_CAPACITE       -5
#define AV_ERR_PLACES         -6   
#define AV_ERR_ETAT           -7
#define AV_ERR_DATE           -8   
#define AV_ERR_HEURES         -9
#define AV_ERR_FICHIER       -10
#define AV_ERR_MAINTENANCE   -11   
#define AV_ERR_VOL           -12   
#define AV_ERR_VOL_AFFECTE   -13   
#define AV_ERR_PASSAGERS     -14   
#define AV_ERR_CRENEAU       -15   

typedef struct Avion {
    char id[ID_MAX];
    char modele[MODELE_MAX];
    int  capaciteMax;
    int  placesReservees;
    int  etat;                 
    char revision[DATE_MAX];   
    char echeance[DATE_MAX];   
    int  heures;               
} Avion;

int id_valide(const char *id);        
int verifier_avion(Avion a);          
int verifier_creneau(const char *depart, const char *arrivee);
int places_disponibles(Avion a);
int ajouter_avion(Avion a);
int modifier_avion(const char *id, Avion a);   
int supprimer_avion(const char *id);
int chercher_avion(const char *id, Avion *a, const char *fichier_sortie);
int filtrer_avions(const char *mot, int etat_filtre, int cap_min,
                   int avec_places, const char *fichier_sortie);

int avion_disponible(const char *id, const char *depart,
                     const char *arrivee, int passagers_prevus);

int avions_disponibles(const char *depart, const char *arrivee,
                       int passagers_prevus, const char *fichier_sortie);

int affecter_avion(const char *id, int num_vol, const char *depart,
                   const char *arrivee, int passagers_prevus);

#endif
