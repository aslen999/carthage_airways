#include <gtk/gtk.h>


void
on_avion_button_ajouter_clicked (GtkButton *button, gpointer user_data);

void
on_avion_button_modifier_clicked (GtkButton *button, gpointer user_data);

void
on_avion_button_supprimer_clicked (GtkButton *button, gpointer user_data);

void
on_avion_button_rechercher_clicked (GtkButton *button, gpointer user_data);

void
on_avion_radio_tous_toggled (GtkToggleButton *togglebutton, gpointer user_data);

void
on_avion_radio_operationnel_toggled (GtkToggleButton *togglebutton, gpointer user_data);

void
on_avion_radio_maintenance_toggled (GtkToggleButton *togglebutton, gpointer user_data);

void
on_avion_spin_capmin_value_changed (GtkSpinButton *spinbutton, gpointer user_data);

void
on_avion_check_dispo_toggled (GtkToggleButton *togglebutton, gpointer user_data);

void
on_avion_button_chercher_dispo_clicked (GtkButton *button, gpointer user_data);

void
on_avion_button_affecter_clicked (GtkButton *button, gpointer user_data);

void
on_avion_treeview_cursor_changed (GtkTreeView *treeview, gpointer user_data);

void
on_perso_avion_button_recherche_clicked (GtkButton *button, gpointer user_data);

const char *
message_avion (int code);

void
afficher_avions (GtkWidget *liste, char *fichier);

void
verifier_maintenance (void);

void
afficher_popup (GtkWidget *w, const char *message);
