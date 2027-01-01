#include <stdio.h>
#include <string.h>
#include "aeroport.h"

#define FICHIER "test_aeroports.txt"

static int total = 0, reussis = 0;

static void verifier(int condition, const char *message)
{
    total++;
    if (condition)
    {
        reussis++;
        printf("[OK]    %s\n", message);
    }
    else
        printf("[ECHEC] %s\n", message);
}

int main()
{
    aeroport a1 = {"A001", "TUN", "Tunis_Carthage", "Tunis", "Tunisie", "Ouvert", 300};
    aeroport a2 = {"A002", "DJE", "Djerba_Zarzis", "Djerba", "Tunisie", "Ferme", 150};
    aeroport a3 = {"A003", "MIR", "Monastir_Habib_Bourguiba", "Monastir", "Tunisie", "Ouvert", 250};
    aeroport r;

    remove(FICHIER); /* on part d'un fichier vide */

    printf("===== TEST AJOUTER =====\n");
    verifier(ajouter(FICHIER, a1) == 1, "ajout A001");
    verifier(ajouter(FICHIER, a2) == 1, "ajout A002");
    verifier(ajouter(FICHIER, a3) == 1, "ajout A003");

    printf("\n===== TEST CHERCHER =====\n");
    r = chercher(FICHIER, "A001");
    verifier(strcmp(r.id, "A001") == 0 && strcmp(r.code_iata, "TUN") == 0 && r.capacite == 300,
             "chercher A001 existant");
    r = chercher(FICHIER, "A999");
    verifier(strcmp(r.id, "-1") == 0, "chercher A999 inexistant retourne -1");

    printf("\n===== TEST MODIFIER =====\n");
    a2.capacite = 200;
    strcpy(a2.statut, "Ouvert");
    verifier(modifier(FICHIER, "A002", a2) == 1, "modifier A002");
    r = chercher(FICHIER, "A002");
    verifier(r.capacite == 200 && strcmp(r.statut, "Ouvert") == 0,
             "A002 a bien capacite 200 et statut Ouvert");
    verifier(modifier(FICHIER, "A999", a2) == 0, "modifier A999 inexistant retourne 0");

    printf("\n===== TEST SUPPRIMER =====\n");
    verifier(supprimer(FICHIER, "A001") == 1, "supprimer A001");
    r = chercher(FICHIER, "A001");
    verifier(strcmp(r.id, "-1") == 0, "A001 introuvable apres suppression");
    r = chercher(FICHIER, "A003");
    verifier(strcmp(r.id, "A003") == 0, "A003 toujours present");
    verifier(supprimer(FICHIER, "A999") == 0, "supprimer A999 inexistant retourne 0");

    printf("\n===== RESULTAT : %d/%d tests reussis =====\n", reussis, total);
    return (reussis == total) ? 0 : 1;
}
