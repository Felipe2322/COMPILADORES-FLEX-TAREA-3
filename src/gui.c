#include <gtk/gtk.h>
#include "lexer_driver.h"
#include "token_store.h"

static GtkWidget *text_input;
static GtkListStore *store;

static void fill_table(void) {
  gtk_list_store_clear(store);

  GtkTreeIter iter;
  for (int i = 0; i < tokens_count(); i++) {
    const Token* t = tokens_get(i);
    if (!t) continue;

    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
      0, t->type,
      1, t->lexeme,
      2, t->line,
      -1
    );
  }
}

static void on_analyze_clicked(GtkButton *btn, gpointer data) {
  (void)btn; (void)data;

  GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_input));
  GtkTextIter start, end;
  gtk_text_buffer_get_start_iter(buffer, &start);
  gtk_text_buffer_get_end_iter(buffer, &end);

  gchar *content = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);
  if (!content) return;

  lex_analyze_string(content);
  fill_table();

  g_free(content);
}

static GtkWidget* make_table(void) {
  store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
  GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));

  GtkCellRenderer *r;

  r = gtk_cell_renderer_text_new();
  gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "Tipo", r, "text", 0, NULL);

  r = gtk_cell_renderer_text_new();
  gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "Lexema", r, "text", 1, NULL);

  r = gtk_cell_renderer_text_new();
  gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "Linea", r, "text", 2, NULL);

  return tree;
}

int main(int argc, char **argv) {
  gtk_init(&argc, &argv);

  GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
  gtk_window_set_title(GTK_WINDOW(win), "Analizador Lexico (FLEX + GTK)");
  gtk_window_set_default_size(GTK_WINDOW(win), 900, 600);
  g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

  GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
  gtk_container_add(GTK_CONTAINER(win), vbox);

  GtkWidget *label = gtk_label_new("Pega tu codigo y dale a Analizar:");
  gtk_box_pack_start(GTK_BOX(vbox), label, FALSE, FALSE, 6);

  GtkWidget *scroll1 = gtk_scrolled_window_new(NULL, NULL);
  text_input = gtk_text_view_new();
  gtk_container_add(GTK_CONTAINER(scroll1), text_input);
  gtk_widget_set_vexpand(scroll1, TRUE);
  gtk_box_pack_start(GTK_BOX(vbox), scroll1, TRUE, TRUE, 6);

  GtkWidget *btn = gtk_button_new_with_label("Analizar");
  g_signal_connect(btn, "clicked", G_CALLBACK(on_analyze_clicked), NULL);
  gtk_box_pack_start(GTK_BOX(vbox), btn, FALSE, FALSE, 6);

  GtkWidget *scroll2 = gtk_scrolled_window_new(NULL, NULL);
  GtkWidget *table = make_table();
  gtk_container_add(GTK_CONTAINER(scroll2), table);
  gtk_widget_set_vexpand(scroll2, TRUE);
  gtk_box_pack_start(GTK_BOX(vbox), scroll2, TRUE, TRUE, 6);

  gtk_widget_show_all(win);
  gtk_main();
  return 0;
}
