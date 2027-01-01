#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <gtk/gtk.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "avion.h"

#define AVION_FICHIER_RESULTAT        "resultat_avions.txt"
#define AVION_FICHIER_RESULTAT_PERSO  "resultat_perso_avions.txt"

enum
{
    AVION_COL_ID,
    AVION_COL_MODELE,
    AVION_COL_CAPACITE,
    AVION_COL_RESERVEES,
    AVION_COL_DISPONIBLES,
    AVION_COL_ETAT,
    AVION_COL_REVISION,
    AVION_COL_ECHEANCE,
    AVION_COL_HEURES,
    AVION_NB_COLONNES
};

const char *
message_avion (int code)
{
    switch (code)
    {
        case AV_OK:              return "Avion ajouté avec succès";
        case AV_ERR_ID_INVALIDE: return "ID invalide (lettres, chiffres, - ou _)";
        case AV_ERR_EXISTE:      return "Cet ID existe déjà";
        case AV_ERR_MODELE:      return "Modèle invalide";
        case AV_ERR_CAPACITE:    return "Capacité invalide (de 1 à 1000)";
        case AV_ERR_PLACES:      return "Places réservées invalides";
        case AV_ERR_ETAT:        return "Choisissez un état";
        case AV_ERR_DATE:        return "Date invalide (JJ/MM/AAAA)";
        case AV_ERR_HEURES:      return "Heures de vol invalides";
        case AV_ERR_FICHIER:     return "Erreur d'accès au fichier";
        case AV_ERR_INTROUVABLE: return "Aucun avion avec cet ID";
        case AV_ERR_MAINTENANCE: return "Avion en maintenance";
        case AV_ERR_VOL:         return "Numéro de vol invalide";
        case AV_ERR_VOL_AFFECTE: return "Ce vol a déjà un avion affecté";
        case AV_ERR_PASSAGERS:   return "Passagers invalides";
        case AV_ERR_CRENEAU:     return "Avion déjà occupé sur ce créneau";
        default:                 return "Erreur inconnue";
    }
}

void
afficher_popup (GtkWidget *w, const char *message)
{
    GtkWidget *popup;

    popup = gtk_message_dialog_new(GTK_WINDOW(gtk_widget_get_toplevel(w)),
                                   GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                                   GTK_MESSAGE_WARNING,
                                   GTK_BUTTONS_OK,
                                   "%s", message);
    gtk_window_set_title(GTK_WINDOW(popup), "Attention");
    gtk_dialog_run(GTK_DIALOG(popup));
    gtk_widget_destroy(popup);
}

void
afficher_avions (GtkWidget *liste, char *fichier)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;
    FILE *f;
    Avion a;
    char rev[DATE_MAX], ech[DATE_MAX];
    char cap[10], res[10], dispo[10], heures[10];

    if (gtk_tree_view_get_column(GTK_TREE_VIEW(liste), 0) == NULL)
    {
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID", renderer,
                 "text", AVION_COL_ID, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Modèle", renderer,
                 "text", AVION_COL_MODELE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Capacité", renderer,
                 "text", AVION_COL_CAPACITE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Réservées", renderer,
                 "text", AVION_COL_RESERVEES, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Disponibles", renderer,
                 "text", AVION_COL_DISPONIBLES, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("État", renderer,
                 "text", AVION_COL_ETAT, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Dernière révision", renderer,
                 "text", AVION_COL_REVISION, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Prochaine échéance", renderer,
                 "text", AVION_COL_ECHEANCE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Heures de vol", renderer,
                 "text", AVION_COL_HEURES, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
    }

    store = gtk_list_store_new(AVION_NB_COLONNES, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING);

    f = fopen(fichier, "r");
    if (f != NULL)
    {
        while (fscanf(f, "%19[^;];%49[^;];%d;%d;%d;%14[^;];%14[^;];%d\n",
                      a.id, a.modele, &a.capaciteMax, &a.placesReservees,
                      &a.etat, rev, ech, &a.heures) == 8)
        {
            sprintf(cap, "%d", a.capaciteMax);
            sprintf(res, "%d", a.placesReservees);
            sprintf(dispo, "%d", places_disponibles(a));
            sprintf(heures, "%d", a.heures);

            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                               AVION_COL_ID, a.id,
                               AVION_COL_MODELE, a.modele,
                               AVION_COL_CAPACITE, cap,
                               AVION_COL_RESERVEES, res,
                               AVION_COL_DISPONIBLES, dispo,
                               AVION_COL_ETAT, (a.etat == AVION_OPERATIONNEL) ?
                                         "Opérationnel" : "En maintenance",
                               AVION_COL_REVISION, rev,
                               AVION_COL_ECHEANCE, ech,
                               AVION_COL_HEURES, heures,
                               -1);
        }
        fclose(f);
    }

    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}


void
verifier_maintenance (void)
{
    FILE *f;
    Avion t[1000];
    char rev[DATE_MAX], ech[DATE_MAX];
    int n = 0, i, j, m, an, aujourdhui;
    time_t maintenant;
    struct tm *date;

    maintenant = time(NULL);
    date = localtime(&maintenant);
    aujourdhui = (date->tm_year + 1900) * 10000 + (date->tm_mon + 1) * 100
                 + date->tm_mday;

    f = fopen(FICHIER_AVIONS, "r");
    if (f == NULL)
        return;
    while (n < 1000 &&
           fscanf(f, "%19[^;];%49[^;];%d;%d;%d;%14[^;];%14[^;];%d\n",
                  t[n].id, t[n].modele, &t[n].capaciteMax, &t[n].placesReservees,
                  &t[n].etat, rev, ech, &t[n].heures) == 8)
    {
        strcpy(t[n].revision, strcmp(rev, "-") == 0 ? "" : rev);
        strcpy(t[n].echeance, strcmp(ech, "-") == 0 ? "" : ech);
        n++;
    }
    fclose(f);

    for (i = 0; i < n; i++)
    {
        if (t[i].etat == AVION_OPERATIONNEL &&
            sscanf(t[i].echeance, "%d/%d/%d", &j, &m, &an) == 3 &&
            an * 10000 + m * 100 + j <= aujourdhui)
        {
            t[i].etat = AVION_MAINTENANCE;
            modifier_avion(t[i].id, t[i]);
        }
    }
}


void
on_avion_button_ajouter_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    Avion a;
    int code;
    

    memset(&a, 0, sizeof a);

    strncpy(a.id, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_id"))), ID_MAX - 1);
    strncpy(a.modele, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_modele"))), MODELE_MAX - 1);
    a.capaciteMax = atoi(gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_cap"))));
    a.placesReservees = atoi(gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_res"))));
    a.etat = gtk_combo_box_get_active(GTK_COMBO_BOX(
            lookup_widget(w, "avion_combo_etat")));
    strncpy(a.revision, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_revision"))), DATE_MAX - 1);
    strncpy(a.echeance, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_echeance"))), DATE_MAX - 1);
    a.heures = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(
            lookup_widget(w, "avion_spin_heures")));

    code = ajouter_avion(a);

    gtk_label_set_text(GTK_LABEL(
            lookup_widget(w, "avion_label_message")), message_avion(code));

        if (code == AV_OK)
    {
        verifier_maintenance();
        afficher_avions(lookup_widget(w, "avion_treeview"), FICHIER_AVIONS);

        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_id")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_modele")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_cap")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_res")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_dispo")), "");
        gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, "avion_combo_etat")), -1);
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_revision")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_echeance")), "");
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(w, "avion_spin_heures")), 0);
        gtk_label_set_text(GTK_LABEL(lookup_widget(w, "avion_label_alerte")), "");
    }
            else
        afficher_popup(w, message_avion(code));
}


void
on_avion_button_modifier_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    Avion a;
    int code;
    char texte[20];
    
    memset(&a, 0, sizeof a);

    strncpy(a.id, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_id"))), ID_MAX - 1);
    strncpy(a.modele, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_modele"))), MODELE_MAX - 1);
    a.capaciteMax = atoi(gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_cap"))));
    a.placesReservees = atoi(gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_res"))));
    a.etat = gtk_combo_box_get_active(GTK_COMBO_BOX(
            lookup_widget(w, "avion_combo_etat")));
    strncpy(a.revision, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_revision"))), DATE_MAX - 1);
    strncpy(a.echeance, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_echeance"))), DATE_MAX - 1);
    a.heures = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(
            lookup_widget(w, "avion_spin_heures")));

    code = modifier_avion(a.id, a);

    if (code == AV_OK)
    {
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "avion_label_message")), "Avion modifié avec succès");

        sprintf(texte, "%d", places_disponibles(a));
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_dispo")), texte);

        verifier_maintenance();
        afficher_avions(lookup_widget(w, "avion_treeview"), FICHIER_AVIONS);
    }
    else
{
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "avion_label_message")), message_avion(code));
        afficher_popup(w, message_avion(code));
}
}


void
on_avion_button_supprimer_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    char id[ID_MAX];
    int code;

    memset(id, 0, sizeof id);
    strncpy(id, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_id"))), ID_MAX - 1);

    code = supprimer_avion(id);

    if (code == AV_OK)
    {
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "avion_label_message")), "Avion supprimé avec succès");

        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_id")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_modele")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_cap")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_res")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_dispo")), "");
        gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, "avion_combo_etat")), -1);
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_revision")), "");
        gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_echeance")), "");
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(w, "avion_spin_heures")), 0);
        gtk_label_set_text(GTK_LABEL(lookup_widget(w, "avion_label_alerte")), "");

        afficher_avions(lookup_widget(w, "avion_treeview"), FICHIER_AVIONS);
    }
    else
{
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "avion_label_message")), message_avion(code));
        afficher_popup(w, message_avion(code));
}
}


void
on_avion_button_rechercher_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    char mot[100], texte[100];
    int etat, cap_min, avec_places, n;

    memset(mot, 0, sizeof mot);
    strncpy(mot, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_recherche"))), 99);

    
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(
            lookup_widget(w, "avion_radio_operationnel"))))
        etat = AVION_OPERATIONNEL;
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(
            lookup_widget(w, "avion_radio_maintenance"))))
        etat = AVION_MAINTENANCE;
    else
        etat = FILTRE_TOUS;

    cap_min = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(
            lookup_widget(w, "avion_spin_capmin")));
    avec_places = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(
            lookup_widget(w, "avion_check_dispo")));

    verifier_maintenance();
    n = filtrer_avions(mot, etat, cap_min, avec_places, AVION_FICHIER_RESULTAT);

    if (n >= 0)
    {
        afficher_avions(lookup_widget(w, "avion_treeview"), AVION_FICHIER_RESULTAT);
        sprintf(texte, "%d avion(s) trouvé(s)", n);
        gtk_label_set_text(GTK_LABEL(lookup_widget(w, "avion_label_message")), texte);
    }
    else
{
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "avion_label_message")), message_avion(n));
        afficher_popup(w, message_avion(n));
}
}

void
on_avion_radio_tous_toggled (GtkToggleButton *togglebutton, gpointer user_data)
{
    if (gtk_toggle_button_get_active(togglebutton))
        on_avion_button_rechercher_clicked((GtkButton *) togglebutton, user_data);
}


void
on_avion_radio_operationnel_toggled (GtkToggleButton *togglebutton, gpointer user_data)
{
    if (gtk_toggle_button_get_active(togglebutton))
        on_avion_button_rechercher_clicked((GtkButton *) togglebutton, user_data);
}


void
on_avion_radio_maintenance_toggled (GtkToggleButton *togglebutton, gpointer user_data)
{
    if (gtk_toggle_button_get_active(togglebutton))
        on_avion_button_rechercher_clicked((GtkButton *) togglebutton, user_data);
}


void
on_avion_spin_capmin_value_changed (GtkSpinButton *spinbutton, gpointer user_data)
{
    on_avion_button_rechercher_clicked((GtkButton *) spinbutton, user_data);
}


void
on_avion_check_dispo_toggled (GtkToggleButton *togglebutton, gpointer user_data)
{
    on_avion_button_rechercher_clicked((GtkButton *) togglebutton, user_data);
}


void
on_avion_button_chercher_dispo_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    char depart[CRENEAU_MAX], arrivee[CRENEAU_MAX], texte[100];
    int passagers, n;

    memset(depart, 0, sizeof depart);
    memset(arrivee, 0, sizeof arrivee);
    strncpy(depart, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_depart"))), CRENEAU_MAX - 1);
    strncpy(arrivee, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_arrivee"))), CRENEAU_MAX - 1);
    passagers = atoi(gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_passagers"))));

    verifier_maintenance();
    n = avions_disponibles(depart, arrivee, passagers, AVION_FICHIER_RESULTAT);

    if (n >= 0)
    {
        afficher_avions(lookup_widget(w, "avion_treeview"), AVION_FICHIER_RESULTAT);
        sprintf(texte, "%d avion(s) disponible(s) sur ce créneau", n);
        gtk_label_set_text(GTK_LABEL(lookup_widget(w, "avion_label_message")), texte);
    }
    else
{
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "avion_label_message")), message_avion(n));
        afficher_popup(w, message_avion(n));
}
}


void
on_avion_button_affecter_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    char id[ID_MAX], depart[CRENEAU_MAX], arrivee[CRENEAU_MAX], texte[100];
    gchar *vol_choisi;
    int vol, passagers, code;

    vol_choisi = gtk_combo_box_get_active_text(GTK_COMBO_BOX(
            lookup_widget(w, "avion_combo_vol")));
    if (vol_choisi == NULL)
    {
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "avion_label_message")), "Choisissez un vol");
        afficher_popup(w, "Choisissez un vol");
        return;
    }
    vol = atoi(vol_choisi);
    g_free(vol_choisi);

    memset(id, 0, sizeof id);
    memset(depart, 0, sizeof depart);
    memset(arrivee, 0, sizeof arrivee);
    strncpy(id, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_id"))), ID_MAX - 1);
    strncpy(depart, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_depart"))), CRENEAU_MAX - 1);
    strncpy(arrivee, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_arrivee"))), CRENEAU_MAX - 1);
    passagers = atoi(gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "avion_entry_passagers"))));

    verifier_maintenance();
    code = affecter_avion(id, vol, depart, arrivee, passagers);

    if (code == AV_OK)
    {
        sprintf(texte, "Avion %s affecté au vol %d", id, vol);
        gtk_label_set_text(GTK_LABEL(lookup_widget(w, "avion_label_message")), texte);
    }
    else
{
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "avion_label_message")), message_avion(code));
        afficher_popup(w, message_avion(code));
}
}


void
on_avion_treeview_cursor_changed (GtkTreeView *treeview, gpointer user_data)
{
    GtkWidget *w = GTK_WIDGET(treeview);
    GtkTreeSelection *selection;
    GtkTreeModel *model;
    GtkTreeIter iter;
    gchar *id, *modele, *cap, *res, *dispo, *etat, *rev, *ech, *heures;
    char alerte[100];
    int j, m, an, aujourdhui;
    time_t maintenant;
    struct tm *date;

    selection = gtk_tree_view_get_selection(treeview);
    if (!gtk_tree_selection_get_selected(selection, &model, &iter))
        return;

    gtk_tree_model_get(model, &iter,
                       AVION_COL_ID, &id,
                       AVION_COL_MODELE, &modele,
                       AVION_COL_CAPACITE, &cap,
                       AVION_COL_RESERVEES, &res,
                       AVION_COL_DISPONIBLES, &dispo,
                       AVION_COL_ETAT, &etat,
                       AVION_COL_REVISION, &rev,
                       AVION_COL_ECHEANCE, &ech,
                       AVION_COL_HEURES, &heures,
                       -1);

    gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_id")), id);
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_modele")), modele);
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_cap")), cap);
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_res")), res);
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_dispo")), dispo);
    if (strcmp(etat, "Opérationnel") == 0)
        gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, "avion_combo_etat")), 0);
    else
        gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, "avion_combo_etat")), 1);
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_revision")),
                       strcmp(rev, "-") == 0 ? "" : rev);
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(w, "avion_entry_echeance")),
                       strcmp(ech, "-") == 0 ? "" : ech);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(w, "avion_spin_heures")),
                              atoi(heures));

    maintenant = time(NULL);
    date = localtime(&maintenant);
    aujourdhui = (date->tm_year + 1900) * 10000 + (date->tm_mon + 1) * 100
                 + date->tm_mday;

    if (sscanf(ech, "%d/%d/%d", &j, &m, &an) != 3)
        strcpy(alerte, "Aucune échéance");
    else if (an * 10000 + m * 100 + j <= aujourdhui)
        sprintf(alerte, "Échéance atteinte (%s) : avion en maintenance", ech);
    else
        sprintf(alerte, "Prochaine maintenance le %s", ech);
    gtk_label_set_text(GTK_LABEL(lookup_widget(w, "avion_label_alerte")), alerte);

    gtk_label_set_text(GTK_LABEL(
            lookup_widget(w, "avion_label_message")), "Avion sélectionné");

    g_free(id);
    g_free(modele);
    g_free(cap);
    g_free(res);
    g_free(dispo);
    g_free(etat);
    g_free(rev);
    g_free(ech);
    g_free(heures);
}


void
on_perso_avion_button_recherche_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *w = GTK_WIDGET(button);
    char mot[100], texte[100];
    int choix, etat, cap_min, n;

    memset(mot, 0, sizeof mot);
    strncpy(mot, gtk_entry_get_text(GTK_ENTRY(
            lookup_widget(w, "perso_avion_entry_recherche"))), 99);

    choix = gtk_combo_box_get_active(GTK_COMBO_BOX(
            lookup_widget(w, "perso_avion_combo_etat")));
    if (choix == 1)
        etat = AVION_OPERATIONNEL;
    else if (choix == 2)
        etat = AVION_MAINTENANCE;
    else
        etat = FILTRE_TOUS;

    cap_min = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(
            lookup_widget(w, "perso_avion_spin_capmin")));

    verifier_maintenance();
    n = filtrer_avions(mot, etat, cap_min, 0, AVION_FICHIER_RESULTAT_PERSO);

    if (n >= 0)
    {
        afficher_avions(lookup_widget(w, "perso_avion_treeview"), AVION_FICHIER_RESULTAT_PERSO);
        sprintf(texte, "%d avion(s) trouvé(s)", n);
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "perso_avion_label_message")), texte);
    }
    else
{
        gtk_label_set_text(GTK_LABEL(
                lookup_widget(w, "perso_avion_label_message")), message_avion(n));
        afficher_popup(w, message_avion(n));
}
}

