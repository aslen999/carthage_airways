#include <gtk/gtk.h>


gboolean
on_fixed14_destroy_event               (GtkWidget       *widget,
                                        GdkEvent        *event,
                                        gpointer         user_data);

void
on_treeview4_row_activated             (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_button12_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_button13_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_button14_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_button15_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_button16_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_a__r_pass_recherche_activate        (GtkEntry        *entry,
                                        gpointer         user_data);

void
on_a__r_pass_button12_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_treeview4_cursor_changed            (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_aer_adm_btn_stats_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_entry_jour_activate         (GtkEntry        *entry,
                                        gpointer         user_data);

gboolean
on_aer_adm_hscale_capacite_change_value
                                        (GtkRange        *range,
                                        GtkScrollType    scroll,
                                        gdouble          value,
                                        gpointer         user_data);

void
on_aer_adm_btn_ajouter_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_modifier_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_supprimer_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_vider_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_rech_id_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_rech_code_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_rech_nom_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_rech_ville_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_multi_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_btn_tout_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_treeview_cursor_changed     (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_aer_admn_btn_stats_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_adm_treeview_stats_cursor_changed
                                        (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_aer_adm_calendar_day_selected       (GtkCalendar     *calendar,
                                        gpointer         user_data);

void
on_aer_pax_entry_recherche_activate    (GtkEntry        *entry,
                                        gpointer         user_data);

void
on_aer_pax_btn_rechercher_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_aer_pax_treeview_cursor_changed     (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_aer_pax_calendar_day_selected       (GtkCalendar     *calendar,
                                        gpointer         user_data);

void
on_button_ajouter_aeroport_clicked     (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_button_modifier_aeroport_clicked    (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_supprimer_aeroport_clicked   (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_vider_aeroport_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_calculer_statistiques_aeroport_clicked (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_rechercher_aeroport_clicked  (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_tout_afficher_aeroport_clicked (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_rechercher_aeroports_passager_clicked (GtkButton       *button,
                                        gpointer         user_data);

void
on_hscale_capacite_aeroport_value_changed (GtkRange        *range,
                                           gpointer         user_data);

void
on_spinbutton_capacite_aeroport_value_changed (GtkSpinButton   *spinbutton,
                                               gpointer         user_data);
