#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"

#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include "aeroport.h"

#define FICHIER_AEROPORTS "aeroports.txt"

static void message_aeroport(GtkWidget *w, GtkMessageType type, const char *texte)
{
    GtkWidget *fenetre = gtk_widget_get_toplevel(w);
    GtkWidget *d = gtk_message_dialog_new(GTK_WINDOW(fenetre),
                       GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                       type, GTK_BUTTONS_OK, "%s", texte);
    gtk_dialog_run(GTK_DIALOG(d));
    gtk_widget_destroy(d);
}

static void copier_texte(char *dest, size_t taille, const char *src)
{
    size_t n;
    while (isspace((unsigned char)*src))
        src++;
    snprintf(dest, taille, "%s", src);
    n = strlen(dest);
    while (n > 0 && isspace((unsigned char)dest[n - 1]))
        dest[--n] = '\0';
}

static int contient_chiffre(const char *s)
{
    for (; *s; s++)
        if (isdigit((unsigned char)*s))
            return 1;
    return 0;
}

static void espaces_en_tirets(char *s)
{
    for (; *s; s++)
        if (*s == ' ')
            *s = '_';
}

static int iata_existe(const char *iata)
{
    aeroport x;
    int trouve = 0;
    FILE *f = fopen(FICHIER_AEROPORTS, "r");

    if (f == NULL)
        return 0;
    while (!trouve && fscanf(f, "%9s %3s %49s %29s %29s %9s %d\n",
                             x.id, x.code_iata, x.nom, x.ville, x.pays,
                             x.statut, &x.capacite) == 7)
        if (strcmp(x.code_iata, iata) == 0)
            trouve = 1;
    fclose(f);
    return trouve;
}

static int lire_et_valider_aeroport(GtkWidget *w, aeroport *a, char *erreur, size_t te)
{
    char id[256], iata[256], nom[256], ville[256], pays[256];
    gchar *choix;
    size_t i;
    int cap;

    copier_texte(id, sizeof id, gtk_entry_get_text(GTK_ENTRY(lookup_widget(w, "entry_id_aeroport"))));
    copier_texte(iata, sizeof iata, gtk_entry_get_text(GTK_ENTRY(lookup_widget(w, "entry_code_iata_aeroport"))));
    copier_texte(nom, sizeof nom, gtk_entry_get_text(GTK_ENTRY(lookup_widget(w, "entry_nom_aeroport"))));
    copier_texte(ville, sizeof ville, gtk_entry_get_text(GTK_ENTRY(lookup_widget(w, "entry_ville_aeroport"))));

    choix = gtk_combo_box_get_active_text(GTK_COMBO_BOX(lookup_widget(w, "combobox_pays_aeroport")));
    copier_texte(pays, sizeof pays, choix ? choix : "");
    g_free(choix);

    cap = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(lookup_widget(w, "spinbutton_capacite_aeroport")));

    if (id[0] == '\0') {
        snprintf(erreur, te, "L'ID de l'aéroport est obligatoire.");
        return 0;
    }
    if (strlen(id) > 9) {
        snprintf(erreur, te, "L'ID est trop long (9 caractères maximum).");
        return 0;
    }
    for (i = 0; id[i]; i++)
        if (!isalnum((unsigned char)id[i])) {
            snprintf(erreur, te, "L'ID ne doit contenir que des lettres et des chiffres.");
            return 0;
        }

    if (strlen(iata) != 3) {
        snprintf(erreur, te, "Le code IATA doit contenir exactement 3 lettres.");
        return 0;
    }
    for (i = 0; i < 3; i++)
        if (!isalpha((unsigned char)iata[i])) {
            snprintf(erreur, te, "Le code IATA ne doit contenir que des lettres.");
            return 0;
        }

    if (nom[0] == '\0' || strlen(nom) > 49) {
        snprintf(erreur, te, "Le nom est obligatoire (49 caractères maximum).");
        return 0;
    }
    if (ville[0] == '\0' || strlen(ville) > 29) {
        snprintf(erreur, te, "La ville est obligatoire (29 caractères maximum).");
        return 0;
    }
    if (contient_chiffre(ville)) {
        snprintf(erreur, te, "La ville ne doit pas contenir de chiffre.");
        return 0;
    }
    if (pays[0] == '\0') {
        snprintf(erreur, te, "Choisissez un pays.");
        return 0;
    }
    if (cap < 1 || cap > 10000) {
        snprintf(erreur, te, "La capacité doit être comprise entre 1 et 10000.");
        return 0;
    }

    memset(a, 0, sizeof *a);
    snprintf(a->id, sizeof a->id, "%s", id);
    for (i = 0; i < 3; i++)
        a->code_iata[i] = (char)toupper((unsigned char)iata[i]);
    snprintf(a->nom, sizeof a->nom, "%s", nom);
    snprintf(a->ville, sizeof a->ville, "%s", ville);
    snprintf(a->pays, sizeof a->pays, "%s", pays);
    espaces_en_tirets(a->nom);
    espaces_en_tirets(a->ville);
    espaces_en_tirets(a->pays);
    snprintf(a->statut, sizeof a->statut, "%s",
             gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(lookup_widget(w, "radiobutton_ouvert_aeroport")))
             ? "Ouvert" : "Ferme");
    a->capacite = cap;
    return 1;
}


gboolean
on_fixed14_destroy_event               (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data)
{

  return FALSE;
}


void
on_treeview4_row_activated             (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{

}


void
on_button12_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button13_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button14_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button15_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button16_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_a__r_pass_recherche_activate        (GtkEntry        *entry,
                                        gpointer         user_data)
{

}


void
on_a__r_pass_button12_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_treeview4_cursor_changed            (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_stats_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_entry_jour_activate         (GtkEntry        *entry,
                                        gpointer         user_data)
{

}


gboolean
on_aer_adm_hscale_capacite_change_value
                                        (GtkRange        *range,
                                        GtkScrollType    scroll,
                                        gdouble          value,
                                        gpointer         user_data)
{

  return FALSE;
}


void
on_aer_adm_btn_ajouter_clicked         (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_modifier_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_supprimer_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_vider_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_rech_id_clicked         (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_rech_code_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_rech_nom_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_rech_ville_clicked      (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_multi_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_btn_tout_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_treeview_cursor_changed     (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_aer_admn_btn_stats_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_adm_treeview_stats_cursor_changed
                                        (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_aer_adm_calendar_day_selected       (GtkCalendar     *calendar,
                                        gpointer         user_data)
{

}


void
on_aer_pax_entry_recherche_activate    (GtkEntry        *entry,
                                        gpointer         user_data)
{

}


void
on_aer_pax_btn_rechercher_clicked      (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_aer_pax_treeview_cursor_changed     (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_aer_pax_calendar_day_selected       (GtkCalendar     *calendar,
                                        gpointer         user_data)
{

}



/* ===== Outils pour Modifier, Supprimer, Rechercher, Vider ===== */

static GtkEntry *saisie(GtkWidget *w, const char *nom)
{
    return GTK_ENTRY(lookup_widget(w, nom));
}

static void tirets_en_espaces(char *s)
{
    for (; *s; s++)
        if (*s == '_')
            *s = ' ';
}

/* Vrai si le code IATA appartient à un AUTRE aéroport */
static int iata_pris_par_un_autre(const char *iata, const char *id)
{
    aeroport x;
    int pris = 0;
    FILE *f = fopen(FICHIER_AEROPORTS, "r");

    if (f == NULL)
        return 0;
    while (!pris && fscanf(f, "%9s %3s %49s %29s %29s %9s %d",
                           x.id, x.code_iata, x.nom, x.ville, x.pays,
                           x.statut, &x.capacite) == 7)
        if (strcmp(x.code_iata, iata) == 0 && strcmp(x.id, id) != 0)
            pris = 1;
    fclose(f);
    return pris;
}

static void choisir_pays(GtkWidget *w, const char *pays)
{
    GtkComboBox *combo = GTK_COMBO_BOX(lookup_widget(w, "combobox_pays_aeroport"));
    GtkTreeModel *modele = gtk_combo_box_get_model(combo);
    GtkTreeIter it;
    gboolean ok = gtk_tree_model_get_iter_first(modele, &it);

    gtk_combo_box_set_active(combo, -1);
    while (ok) {
        gchar *texte;
        int egal;

        gtk_tree_model_get(modele, &it, 0, &texte, -1);
        egal = texte != NULL && strcmp(texte, pays) == 0;
        g_free(texte);
        if (egal) {
            gtk_combo_box_set_active_iter(combo, &it);
            return;
        }
        ok = gtk_tree_model_iter_next(modele, &it);
    }
}

static void remplir_formulaire(GtkWidget *w, aeroport a)
{
    tirets_en_espaces(a.nom);
    tirets_en_espaces(a.ville);
    tirets_en_espaces(a.pays);

    gtk_entry_set_text(saisie(w, "entry_id_aeroport"), a.id);
    gtk_entry_set_text(saisie(w, "entry_code_iata_aeroport"), a.code_iata);
    gtk_entry_set_text(saisie(w, "entry_nom_aeroport"), a.nom);
    gtk_entry_set_text(saisie(w, "entry_ville_aeroport"), a.ville);
    choisir_pays(w, a.pays);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(lookup_widget(w,
        strcmp(a.statut, "Ouvert") == 0 ? "radiobutton_ouvert_aeroport"
                                        : "radiobutton_ferme_aeroport")), TRUE);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(w, "spinbutton_capacite_aeroport")),
                              a.capacite);
}

static void vider_formulaire(GtkWidget *w)
{
    gtk_entry_set_text(saisie(w, "entry_id_aeroport"), "");
    gtk_entry_set_text(saisie(w, "entry_code_iata_aeroport"), "");
    gtk_entry_set_text(saisie(w, "entry_nom_aeroport"), "");
    gtk_entry_set_text(saisie(w, "entry_ville_aeroport"), "");
    gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, "combobox_pays_aeroport")), -1);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(lookup_widget(w, "radiobutton_ouvert_aeroport")), TRUE);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(w, "spinbutton_capacite_aeroport")), 1);
}

/* critere : -1 = tout, 0 = ID, 1 = code, 2 = nom, 3 = ville, 4 = ville + pays */
static int correspond(const aeroport *x, int critere, const char *v1, const char *v2)
{
    switch (critere) {
    case 0: return strcmp(x->id, v1) == 0;
    case 1: return g_ascii_strcasecmp(x->code_iata, v1) == 0;
    case 2: return g_ascii_strcasecmp(x->nom, v1) == 0;
    case 3: return g_ascii_strcasecmp(x->ville, v1) == 0;
    case 4: return (v1[0] == '\0' || g_ascii_strcasecmp(x->ville, v1) == 0)
                && (v2[0] == '\0' || strcmp(v2, "Tous") == 0
                    || g_ascii_strcasecmp(x->pays, v2) == 0);
    default: return 1;
    }
}

/* Copie dans la fiche l'aéroport d'une ligne du tableau */
static void ligne_vers_fiche(GtkWidget *w, GtkTreeModel *modele, GtkTreeIter *it)
{
    gchar *id;
    aeroport a;

    gtk_tree_model_get(modele, it, 0, &id, -1);
    a = chercher(FICHIER_AEROPORTS, id);
    g_free(id);
    if (strcmp(a.id, "-1") != 0)
        remplir_formulaire(w, a);
}

/* Clic sur une ligne du tableau admin */
static void on_ligne_admin_choisie(GtkTreeView *vue, gpointer user_data)
{
    GtkTreeModel *modele;
    GtkTreeIter it;

    if (gtk_tree_selection_get_selected(gtk_tree_view_get_selection(vue), &modele, &it))
        ligne_vers_fiche(GTK_WIDGET(vue), modele, &it);
}

/* Remplit le tableau ; renvoie le nombre de lignes */
static int remplir_tableau(GtkWidget *w, int critere, const char *v1, const char *v2,
                           int ouverts, int trier)
{
    static const char *titres[] = {"ID", "Code", "Nom", "Ville", "Pays", "Statut", "Capacité"};
    GtkTreeView *vue = GTK_TREE_VIEW(lookup_widget(w, "treeview_aeroport"));
    GtkListStore *liste;
    GtkTreeIter it;
    GtkTreeViewColumn *col;
    aeroport x;
    int i, n = 0;
    FILE *f;

    while ((col = gtk_tree_view_get_column(vue, 0)) != NULL)
        gtk_tree_view_remove_column(vue, col);
    for (i = 0; i < 7; i++)
        gtk_tree_view_insert_column_with_attributes(vue, -1, titres[i],
            gtk_cell_renderer_text_new(), "text", i, NULL);

    liste = gtk_list_store_new(7, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);

    f = fopen(FICHIER_AEROPORTS, "r");
    if (f != NULL) {
        while (fscanf(f, "%9s %3s %49s %29s %29s %9s %d",
                      x.id, x.code_iata, x.nom, x.ville, x.pays,
                      x.statut, &x.capacite) == 7) {
            if (!correspond(&x, critere, v1, v2))
                continue;
            if (ouverts && strcmp(x.statut, "Ouvert") != 0)
                continue;
            tirets_en_espaces(x.nom);
            tirets_en_espaces(x.ville);
            tirets_en_espaces(x.pays);
            gtk_list_store_append(liste, &it);
            gtk_list_store_set(liste, &it, 0, x.id, 1, x.code_iata, 2, x.nom,
                               3, x.ville, 4, x.pays, 5, x.statut, 6, x.capacite, -1);
            n++;
        }
        fclose(f);
    }
    if (trier)
        gtk_tree_sortable_set_sort_column_id(GTK_TREE_SORTABLE(liste), 2, GTK_SORT_ASCENDING);

    gtk_tree_view_set_model(vue, GTK_TREE_MODEL(liste));
    g_object_unref(liste);

    /* le signal de sélection n'est branché qu'une seule fois */
    if (g_object_get_data(G_OBJECT(vue), "branche") == NULL) {
        g_signal_connect(vue, "cursor-changed", G_CALLBACK(on_ligne_admin_choisie), NULL);
        g_object_set_data(G_OBJECT(vue), "branche", GINT_TO_POINTER(1));
    }
    return n;
}

static void actualiser_tableau(GtkWidget *w)
{
    remplir_tableau(w, -1, "", "", 0, 0);
}


void
on_button_ajouter_aeroport_clicked     (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
    aeroport a;
    char erreur[200];
    GtkWidget *w = objet_graphique;

    if (!lire_et_valider_aeroport(w, &a, erreur, sizeof erreur)) {
        message_aeroport(w, GTK_MESSAGE_WARNING, erreur);
        return;
    }
    if (strcmp(chercher(FICHIER_AEROPORTS, a.id).id, "-1") != 0) {
        message_aeroport(w, GTK_MESSAGE_ERROR, "Cet ID existe déjà.");
        return;
    }
    if (iata_existe(a.code_iata)) {
        message_aeroport(w, GTK_MESSAGE_ERROR, "Ce code IATA existe déjà.");
        return;
    }
    if (ajouter(FICHIER_AEROPORTS, a) == 1) {
        actualiser_tableau(w);
        message_aeroport(w, GTK_MESSAGE_INFO, "Aéroport ajouté avec succès.");
    } else
        message_aeroport(w, GTK_MESSAGE_ERROR,
                         "Impossible d'écrire dans le fichier des aéroports.");
}


void
on_button_modifier_aeroport_clicked    (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    aeroport a;
    char erreur[200];

    if (!lire_et_valider_aeroport(w, &a, erreur, sizeof erreur)) {
        message_aeroport(w, GTK_MESSAGE_WARNING, erreur);
        return;
    }
    if (strcmp(chercher(FICHIER_AEROPORTS, a.id).id, "-1") == 0) {
        message_aeroport(w, GTK_MESSAGE_ERROR, "Aucun aéroport avec cet ID.");
        return;
    }
    if (iata_pris_par_un_autre(a.code_iata, a.id)) {
        message_aeroport(w, GTK_MESSAGE_ERROR, "Ce code IATA existe déjà.");
        return;
    }
    if (modifier(FICHIER_AEROPORTS, a.id, a) == 1) {
        actualiser_tableau(w);
        message_aeroport(w, GTK_MESSAGE_INFO, "Aéroport modifié avec succès.");
    } else
        message_aeroport(w, GTK_MESSAGE_ERROR, "La modification a échoué.");
}


void
on_button_supprimer_aeroport_clicked   (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    GtkWidget *d;
    char id[256];
    int reponse;

    copier_texte(id, sizeof id, gtk_entry_get_text(saisie(w, "entry_id_aeroport")));
    if (id[0] == '\0' || strlen(id) > 9) {
        message_aeroport(w, GTK_MESSAGE_WARNING, "Saisissez l'ID de l'aéroport à supprimer.");
        return;
    }
    if (strcmp(chercher(FICHIER_AEROPORTS, id).id, "-1") == 0) {
        message_aeroport(w, GTK_MESSAGE_ERROR, "Aucun aéroport avec cet ID.");
        return;
    }

    d = gtk_message_dialog_new(GTK_WINDOW(gtk_widget_get_toplevel(w)), GTK_DIALOG_MODAL,
                               GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO,
                               "Supprimer l'aéroport %s ?", id);
    reponse = gtk_dialog_run(GTK_DIALOG(d));
    gtk_widget_destroy(d);
    if (reponse != GTK_RESPONSE_YES)
        return;

    if (supprimer(FICHIER_AEROPORTS, id) == 1) {
        vider_formulaire(w);
        actualiser_tableau(w);
        message_aeroport(w, GTK_MESSAGE_INFO, "Aéroport supprimé.");
    } else
        message_aeroport(w, GTK_MESSAGE_ERROR, "La suppression a échoué.");
}


void
on_button_vider_aeroport_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{
    vider_formulaire(GTK_WIDGET(button));
}


void
on_button_calculer_statistiques_aeroport_clicked (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_button_rechercher_aeroport_clicked  (GtkButton       *button,
                                        gpointer         user_data)
{
    static const char *champs[] = {"entry_critere_id_aeroport", "entry_critere_code_aeroport",
                                   "entry_critere_nom_aeroport", "entry_critere_ville_aeroport",
                                   "entry_critere_multi_ville_aeroport"};
    GtkWidget *w = GTK_WIDGET(button);
    char v1[256], v2[256] = "";
    int page, ouverts, trier;

    page = gtk_notebook_get_current_page(GTK_NOTEBOOK(lookup_widget(w, "notebook_recherche_aeroport")));
    if (page < 0 || page > 4)
        return;
    copier_texte(v1, sizeof v1, gtk_entry_get_text(saisie(w, champs[page])));
    if (page == 4) {
        gchar *pays = gtk_combo_box_get_active_text(GTK_COMBO_BOX(
                          lookup_widget(w, "combobox_critere_multi_pays_aeroport")));
        copier_texte(v2, sizeof v2, pays ? pays : "");
        g_free(pays);
    }
    if (v1[0] == '\0' && v2[0] == '\0') {
        message_aeroport(w, GTK_MESSAGE_WARNING, "Saisissez une valeur à rechercher.");
        return;
    }
    /* dans le fichier, les espaces sont enregistrés en tirets bas */
    espaces_en_tirets(v1);
    espaces_en_tirets(v2);

    ouverts = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(lookup_widget(w, "checkbutton_ouverts_aeroport")));
    trier = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(lookup_widget(w, "checkbutton_trier_nom_aeroport")));

    if (remplir_tableau(w, page, v1, v2, ouverts, trier) == 0)
        message_aeroport(w, GTK_MESSAGE_INFO, "Aucun aéroport trouvé.");
    else {
        /* la fiche montre la première ligne affichée, même après un tri */
        GtkTreeModel *modele = gtk_tree_view_get_model(
                                   GTK_TREE_VIEW(lookup_widget(w, "treeview_aeroport")));
        GtkTreeIter it;

        if (gtk_tree_model_get_iter_first(modele, &it))
            ligne_vers_fiche(w, modele, &it);
    }
}


void
on_button_tout_afficher_aeroport_clicked (GtkButton       *button,
                                        gpointer         user_data)
{
    actualiser_tableau(GTK_WIDGET(button));
}


/* ===== Interface passager ===== */

static void mettre_label(GtkWidget *w, const char *nom, const char *texte)
{
    gtk_label_set_text(GTK_LABEL(lookup_widget(w, nom)), texte);
}

static void vider_carte(GtkWidget *w)
{
    static const char *labels[] = {"label_valeur_carte_nom_aeroport", "label_valeur_carte_ville_aeroport",
        "label_valeur_carte_pays_aeroport", "label_valeur_carte_statut_aeroport",
        "label_valeur_carte_departs_aeroport", "label_valeur_carte_arrivees_aeroport"};
    int i;

    for (i = 0; i < 6; i++)
        mettre_label(w, labels[i], "-");
}

/* Affiche dans la carte la ligne choisie dans le tableau */
static void on_ligne_passager_choisie(GtkTreeView *vue, gpointer user_data)
{
    GtkTreeModel *modele;
    GtkTreeIter it;
    gchar *nom, *ville, *pays, *statut;
    GtkWidget *w = GTK_WIDGET(vue);

    if (!gtk_tree_selection_get_selected(gtk_tree_view_get_selection(vue), &modele, &it))
        return;
    gtk_tree_model_get(modele, &it, 1, &nom, 2, &ville, 3, &pays, 4, &statut, -1);
    mettre_label(w, "label_valeur_carte_nom_aeroport", nom);
    mettre_label(w, "label_valeur_carte_ville_aeroport", ville);
    mettre_label(w, "label_valeur_carte_pays_aeroport", pays);
    mettre_label(w, "label_valeur_carte_statut_aeroport", statut);
    g_free(nom);
    g_free(ville);
    g_free(pays);
    g_free(statut);
}

/* Recherche partielle, sans tenir compte des majuscules */
static int contient(const char *texte, const char *valeur)
{
    gchar *t = g_ascii_strdown(texte, -1);
    gchar *v = g_ascii_strdown(valeur, -1);
    int ok = strstr(t, v) != NULL;

    g_free(t);
    g_free(v);
    return ok;
}


void
on_button_rechercher_aeroports_passager_clicked (GtkButton       *button,
                                        gpointer         user_data)
{
    static const char *titres[] = {"Code", "Nom", "Ville", "Pays", "Statut"};
    GtkWidget *w = GTK_WIDGET(button);
    GtkTreeView *vue = GTK_TREE_VIEW(lookup_widget(w, "treeview_aeroports_passager"));
    GtkListStore *liste;
    GtkTreeIter it;
    GtkTreeViewColumn *col;
    aeroport x;
    char valeur[256];
    gchar *choix, *critere;
    int i, n = 0, ouverts, fermes, trier;
    FILE *f;

    copier_texte(valeur, sizeof valeur, gtk_entry_get_text(saisie(w, "entry_recherche_aeroports_passager")));
    espaces_en_tirets(valeur);
    choix = gtk_combo_box_get_active_text(GTK_COMBO_BOX(lookup_widget(w, "combobox_critere_aeroports_passager")));
    critere = g_ascii_strdown(choix ? choix : "", -1);
    g_free(choix);

    ouverts = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(lookup_widget(w, "radiobutton_ouverts_aeroports_passager")));
    fermes = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(lookup_widget(w, "radiobutton_fermes_aeroports_passager")));
    trier = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(lookup_widget(w, "checkbutton_trier_nom_aeroports_passager")));

    while ((col = gtk_tree_view_get_column(vue, 0)) != NULL)
        gtk_tree_view_remove_column(vue, col);
    for (i = 0; i < 5; i++)
        gtk_tree_view_insert_column_with_attributes(vue, -1, titres[i],
            gtk_cell_renderer_text_new(), "text", i, NULL);
    liste = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING);

    f = fopen(FICHIER_AEROPORTS, "r");
    if (f != NULL) {
        while (fscanf(f, "%9s %3s %49s %29s %29s %9s %d",
                      x.id, x.code_iata, x.nom, x.ville, x.pays,
                      x.statut, &x.capacite) == 7) {
            int code = contient(x.code_iata, valeur), nom = contient(x.nom, valeur);
            int ville = contient(x.ville, valeur), pays = contient(x.pays, valeur);
            int ok;

            if (strstr(critere, "code") != NULL || strstr(critere, "iata") != NULL)
                ok = code;
            else if (strstr(critere, "nom") != NULL)
                ok = nom;
            else if (strstr(critere, "ville") != NULL)
                ok = ville;
            else if (strstr(critere, "pays") != NULL)
                ok = pays;
            else
                ok = code || nom || ville || pays;

            if (!ok || (ouverts && strcmp(x.statut, "Ouvert") != 0)
                    || (fermes && strcmp(x.statut, "Ferme") != 0))
                continue;
            tirets_en_espaces(x.nom);
            tirets_en_espaces(x.ville);
            tirets_en_espaces(x.pays);
            gtk_list_store_append(liste, &it);
            gtk_list_store_set(liste, &it, 0, x.code_iata, 1, x.nom, 2, x.ville,
                               3, x.pays, 4, x.statut, -1);
            n++;
        }
        fclose(f);
    }
    g_free(critere);
    if (trier)
        gtk_tree_sortable_set_sort_column_id(GTK_TREE_SORTABLE(liste), 1, GTK_SORT_ASCENDING);

    gtk_tree_view_set_model(vue, GTK_TREE_MODEL(liste));
    g_object_unref(liste);

    /* le signal de sélection n'est branché qu'une seule fois */
    if (g_object_get_data(G_OBJECT(vue), "branche") == NULL) {
        g_signal_connect(vue, "cursor-changed", G_CALLBACK(on_ligne_passager_choisie), NULL);
        g_object_set_data(G_OBJECT(vue), "branche", GINT_TO_POINTER(1));
    }

    vider_carte(w);
    if (n == 0) {
        message_aeroport(w, GTK_MESSAGE_INFO, "Aucun aéroport trouvé.");
    } else {
        GtkTreePath *chemin = gtk_tree_path_new_first();
        gtk_tree_view_set_cursor(vue, chemin, NULL, FALSE);
        gtk_tree_path_free(chemin);
    }
}

void
on_hscale_capacite_aeroport_value_changed (GtkRange        *range,
                                           gpointer         user_data)
{
    GtkWidget *spin = lookup_widget(GTK_WIDGET(range), "spinbutton_capacite_aeroport");
    gdouble v = gtk_range_get_value(range);

    if (gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin)) != v)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin), v);
}

void
on_spinbutton_capacite_aeroport_value_changed (GtkSpinButton   *spinbutton,
                                               gpointer         user_data)
{
    GtkWidget *echelle = lookup_widget(GTK_WIDGET(spinbutton), "hscale_capacite_aeroport");
    gdouble v = gtk_spin_button_get_value(spinbutton);

    if (gtk_range_get_value(GTK_RANGE(echelle)) != v)
        gtk_range_set_value(GTK_RANGE(echelle), v);
}

