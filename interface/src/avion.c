#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "avion.h"

#define MAX_AVIONS   1000
#define FICHIER_TMP  "avions.tmp"
static void ecrire_ligne(FILE *f, const Avion *a)
{
    fprintf(f, "%s;%s;%d;%d;%d;%s;%s;%d\n",
            a->id, a->modele, a->capaciteMax, a->placesReservees, a->etat,
            a->revision[0] ? a->revision : "-",
            a->echeance[0] ? a->echeance : "-",
            a->heures);
}

static int charger(Avion t[])
{
    FILE *f = fopen(FICHIER_AVIONS, "r");
    char ligne[256], rev[DATE_MAX], ech[DATE_MAX];
    Avion a;
    int n = 0;

    if (!f) return 0;
    while (n < MAX_AVIONS && fgets(ligne, sizeof ligne, f)) {
        if (sscanf(ligne, "%19[^;];%49[^;];%d;%d;%d;%14[^;];%14[^;];%d",
                   a.id, a.modele, &a.capaciteMax, &a.placesReservees,
                   &a.etat, rev, ech, &a.heures) == 8) {
            strcpy(a.revision, strcmp(rev, "-") == 0 ? "" : rev);
            strcpy(a.echeance, strcmp(ech, "-") == 0 ? "" : ech);
            t[n++] = a;
        }
    }
    fclose(f);
    return n;
}

static int sauver(const Avion t[], int n)
{
    FILE *f = fopen(FICHIER_TMP, "w");
    int i;

    if (!f) return AV_ERR_FICHIER;
    for (i = 0; i < n; i++)
        ecrire_ligne(f, &t[i]);
    if (fclose(f) != 0) {
        remove(FICHIER_TMP);
        return AV_ERR_FICHIER;
    }
    if (rename(FICHIER_TMP, FICHIER_AVIONS) != 0)
        return AV_ERR_FICHIER;
    return AV_OK;
}

static int trouver(const Avion t[], int n, const char *id)
{
    int i;

    for (i = 0; i < n; i++)
        if (strcmp(t[i].id, id) == 0)
            return i;
    return -1;
}

static int contient(const char *texte, const char *mot)
{
    size_t i, j, lm = strlen(mot);

    if (lm == 0) return 1;
    for (i = 0; texte[i]; i++) {
        for (j = 0; j < lm && texte[i + j] &&
                    tolower((unsigned char)texte[i + j]) ==
                    tolower((unsigned char)mot[j]); j++)
            ;
        if (j == lm) return 1;
    }
    return 0;
}

static int date_valide(const char *d, long *cle)
{
    static const int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int i, j, m, an, max;

    if (strlen(d) != 10) return 0;
    for (i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (d[i] != '/') return 0;
        } else if (!isdigit((unsigned char)d[i])) {
            return 0;
        }
    }
    j = atoi(d);
    m = atoi(d + 3);
    an = atoi(d + 6);
    if (an < 1900 || an > 2100 || m < 1 || m > 12) return 0;
    max = jours[m - 1];
    if (m == 2 && ((an % 4 == 0 && an % 100 != 0) || an % 400 == 0))
        max = 29;
    if (j < 1 || j > max) return 0;
    *cle = (long)an * 10000 + m * 100 + j;
    return 1;
}

static int creneau_valide(const char *s, long long *cle)
{
    char jour[11];
    long cj = 0;
    int i, h, m;

    if (!s || strlen(s) != 16 || s[10] != ' ') return 0;
    for (i = 11; i < 16; i++) {
        if (i == 13) {
            if (s[i] != ':') return 0;
        } else if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }
    memcpy(jour, s, 10);
    jour[10] = '\0';
    if (!date_valide(jour, &cj)) return 0;
    h = atoi(s + 11);
    m = atoi(s + 14);
    if (h > 23 || m > 59) return 0;
    *cle = (long long)cj * 10000 + h * 100 + m;
    return 1;
}

int id_valide(const char *id)
{
    size_t i, len;

    if (!id) return 0;
    len = strlen(id);
    if (len == 0 || len >= ID_MAX) return 0;
    for (i = 0; i < len; i++)
        if (!isalnum((unsigned char)id[i]) && id[i] != '-' && id[i] != '_')
            return 0;
    return 1;
}

int verifier_avion(Avion a)
{
    long c1 = 0, c2 = 0;
    int i, texte = 0;

    if (!id_valide(a.id)) return AV_ERR_ID_INVALIDE;

    for (i = 0; i < MODELE_MAX && a.modele[i]; i++) {
        if (a.modele[i] == ';' || a.modele[i] == '\n' || a.modele[i] == '\r')
            return AV_ERR_MODELE;
        if (!isspace((unsigned char)a.modele[i])) texte = 1;
    }
    if (!texte) return AV_ERR_MODELE;

    if (a.capaciteMax <= 0 || a.capaciteMax > 1000) return AV_ERR_CAPACITE;
    if (a.placesReservees < 0 || a.placesReservees > a.capaciteMax)
        return AV_ERR_PLACES;
    if (a.etat != AVION_OPERATIONNEL && a.etat != AVION_MAINTENANCE)
        return AV_ERR_ETAT;
    if (a.heures < 0) return AV_ERR_HEURES;

    if (a.revision[0] && !date_valide(a.revision, &c1)) return AV_ERR_DATE;
    if (a.echeance[0] && !date_valide(a.echeance, &c2)) return AV_ERR_DATE;
    if (a.revision[0] && a.echeance[0] && c2 < c1) return AV_ERR_DATE;

    return AV_OK;
}

int verifier_creneau(const char *depart, const char *arrivee)
{
    long long d, a;

    if (!creneau_valide(depart, &d)) return AV_ERR_DATE;
    if (arrivee && (!creneau_valide(arrivee, &a) || a <= d)) return AV_ERR_DATE;
    return AV_OK;
}

int places_disponibles(Avion a)
{
    return a.capaciteMax - a.placesReservees;
}

int ajouter_avion(Avion a)
{
    Avion t[MAX_AVIONS];
    int n, r;

    r = verifier_avion(a);
    if (r != AV_OK) return r;

    n = charger(t);
    if (trouver(t, n, a.id) >= 0) return AV_ERR_EXISTE;
    if (n >= MAX_AVIONS) return AV_ERR_FICHIER;

    t[n++] = a;
    return sauver(t, n);
}

int modifier_avion(const char *id, Avion a)
{
    Avion t[MAX_AVIONS];
    int n, i, r;

    if (!id_valide(id)) return AV_ERR_ID_INVALIDE;

    n = charger(t);
    i = trouver(t, n, id);
    if (i < 0) return AV_ERR_INTROUVABLE;

    strcpy(a.id, id);                 
    r = verifier_avion(a);
    if (r != AV_OK) return r;

    t[i] = a;
    return sauver(t, n);
}

int supprimer_avion(const char *id)
{
    Avion t[MAX_AVIONS];
    int n, i, j;

    if (!id_valide(id)) return AV_ERR_ID_INVALIDE;

    n = charger(t);
    i = trouver(t, n, id);
    if (i < 0) return AV_ERR_INTROUVABLE;

    for (j = i; j < n - 1; j++)
        t[j] = t[j + 1];
    return sauver(t, n - 1);
}

int chercher_avion(const char *id, Avion *a, const char *fichier_sortie)
{
    Avion t[MAX_AVIONS];
    FILE *f;
    int n, i;

    if (!fichier_sortie) return AV_ERR_FICHIER;
    f = fopen(fichier_sortie, "w");          
    if (!f) return AV_ERR_FICHIER;

    if (!id_valide(id)) {
        fclose(f);
        return AV_ERR_ID_INVALIDE;
    }
    n = charger(t);
    i = trouver(t, n, id);
    if (i < 0) {
        fclose(f);
        return AV_ERR_INTROUVABLE;
    }
    if (a) *a = t[i];
    ecrire_ligne(f, &t[i]);
    fclose(f);
    return AV_OK;
}

int filtrer_avions(const char *mot, int etat_filtre, int cap_min,
                   int avec_places, const char *fichier_sortie)
{
    Avion t[MAX_AVIONS];
    FILE *f;
    int n, i, k = 0;

    if (!fichier_sortie) return AV_ERR_FICHIER;
    f = fopen(fichier_sortie, "w");          
    if (!f) return AV_ERR_FICHIER;

    if (etat_filtre != FILTRE_TOUS && etat_filtre != AVION_OPERATIONNEL &&
        etat_filtre != AVION_MAINTENANCE) {
        fclose(f);
        return AV_ERR_ETAT;
    }
    if (cap_min < 0) {
        fclose(f);
        return AV_ERR_CAPACITE;
    }
    if (!mot) mot = "";

    n = charger(t);
    for (i = 0; i < n; i++) {
        if (!contient(t[i].id, mot) && !contient(t[i].modele, mot)) continue;
        if (etat_filtre != FILTRE_TOUS && t[i].etat != etat_filtre) continue;
        if (t[i].capaciteMax < cap_min) continue;
        if (avec_places && places_disponibles(t[i]) <= 0) continue;
        ecrire_ligne(f, &t[i]);
        k++;
    }
    fclose(f);
    return k;
}

int avion_disponible(const char *id, const char *depart,
                     const char *arrivee, int passagers_prevus)
{
    Avion t[MAX_AVIONS];
    char ligne[200], id2[ID_MAX], dep2[CRENEAU_MAX], arr2[CRENEAU_MAX];
    long long d, a, d2, a2;
    int n, i, vol2, pax2;
    FILE *f;

    if (!id_valide(id)) return AV_ERR_ID_INVALIDE;
    if (!creneau_valide(depart, &d) || !creneau_valide(arrivee, &a) || a <= d)
        return AV_ERR_DATE;

    n = charger(t);
    i = trouver(t, n, id);
    if (i < 0) return AV_ERR_INTROUVABLE;
    if (t[i].etat != AVION_OPERATIONNEL) return AV_ERR_MAINTENANCE;
    if (passagers_prevus <= 0 || passagers_prevus > t[i].capaciteMax)
        return AV_ERR_PASSAGERS;

    f = fopen(FICHIER_AFFECTATIONS, "r");
    if (f) {
        while (fgets(ligne, sizeof ligne, f)) {
            if (sscanf(ligne, "%d;%19[^;];%19[^;];%19[^;];%d",
                       &vol2, id2, dep2, arr2, &pax2) == 5 &&
                strcmp(id2, id) == 0 &&
                creneau_valide(dep2, &d2) && creneau_valide(arr2, &a2) &&
                d < a2 && d2 < a) {              
                fclose(f);
                return AV_ERR_CRENEAU;
            }
        }
        fclose(f);
    }
    return AV_OK;
}

int avions_disponibles(const char *depart, const char *arrivee,
                       int passagers_prevus, const char *fichier_sortie)
{
    Avion t[MAX_AVIONS];
    long long d, a;
    FILE *f;
    int n, i, k = 0;

    if (!fichier_sortie) return AV_ERR_FICHIER;
    f = fopen(fichier_sortie, "w");         
    if (!f) return AV_ERR_FICHIER;

    if (!creneau_valide(depart, &d) || !creneau_valide(arrivee, &a) || a <= d) {
        fclose(f);
        return AV_ERR_DATE;
    }
    if (passagers_prevus <= 0) {
        fclose(f);
        return AV_ERR_PASSAGERS;
    }

    n = charger(t);
    for (i = 0; i < n; i++) {
        if (avion_disponible(t[i].id, depart, arrivee, passagers_prevus) == AV_OK) {
            ecrire_ligne(f, &t[i]);
            k++;
        }
    }
    fclose(f);
    return k;
}

int affecter_avion(const char *id, int num_vol, const char *depart,
                   const char *arrivee, int passagers_prevus)
{
    char ligne[200];
    int vol2, r;
    FILE *f;

    if (num_vol <= 0) return AV_ERR_VOL;

    r = avion_disponible(id, depart, arrivee, passagers_prevus);
    if (r != AV_OK) return r;

    f = fopen(FICHIER_AFFECTATIONS, "r");
    if (f) {
        while (fgets(ligne, sizeof ligne, f)) {
            if (sscanf(ligne, "%d;", &vol2) == 1 && vol2 == num_vol) {
                fclose(f);
                return AV_ERR_VOL_AFFECTE;
            }
        }
        fclose(f);
    }

    f = fopen(FICHIER_AFFECTATIONS, "a");
    if (!f) return AV_ERR_FICHIER;
    fprintf(f, "%d;%s;%s;%s;%d\n", num_vol, id, depart, arrivee, passagers_prevus);
    fclose(f);
    return AV_OK;
}
