#include "ui.h"

#include <stdexcept>

namespace ui {

GtkWidget *label(const char *text) {
    GtkWidget *widget = gtk_label_new(text);
    gtk_label_set_xalign(GTK_LABEL(widget), 0.0f);
    gtk_label_set_line_wrap(GTK_LABEL(widget), TRUE);
    return widget;
}

GtkWidget *entry(const char *placeholder) {
    GtkWidget *widget = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(widget), placeholder);
    gtk_widget_set_hexpand(widget, TRUE);
    return widget;
}

GtkWidget *button(const char *text, GCallback callback, gpointer data) {
    GtkWidget *widget = gtk_button_new_with_label(text);
    g_signal_connect(widget, "clicked", callback, data);
    return widget;
}

GtkWidget *iconButton(const char *text, const char *iconName, GCallback callback, gpointer data) {
    GtkWidget *widget = button(text, callback, data);
    GtkWidget *image = gtk_image_new_from_icon_name(iconName, GTK_ICON_SIZE_BUTTON);
    gtk_button_set_image(GTK_BUTTON(widget), image);
    gtk_button_set_always_show_image(GTK_BUTTON(widget), TRUE);
    return widget;
}

GtkWidget *list() {
    GtkWidget *widget = gtk_list_box_new();
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(widget), GTK_SELECTION_NONE);
    return widget;
}

GtkWidget *scrolled(GtkWidget *child, int height) {
    GtkWidget *window = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_size_request(window, -1, height);
    gtk_container_add(GTK_CONTAINER(window), child);
    return window;
}

GtkWidget *verticalBox(int spacing) { return gtk_box_new(GTK_ORIENTATION_VERTICAL, spacing); }
GtkWidget *grid(int rowSpacing, int columnSpacing) {
    GtkWidget *widget = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(widget), rowSpacing);
    gtk_grid_set_column_spacing(GTK_GRID(widget), columnSpacing);
    return widget;
}

void row(GtkWidget *gridWidget, int rowNumber, const char *caption, GtkWidget *widget) {
    gtk_grid_attach(GTK_GRID(gridWidget), label(caption), 0, rowNumber, 1, 1);
    gtk_grid_attach(GTK_GRID(gridWidget), widget, 1, rowNumber, 1, 1);
}

void add(GtkWidget *box, GtkWidget *widget, bool expand) {
    gtk_box_pack_start(GTK_BOX(box), widget, expand, expand, 0);
}

void addListItem(GtkWidget *listWidget, const std::string &value) {
    GtkWidget *item = label(value.c_str());
    gtk_container_set_border_width(GTK_CONTAINER(item), 5);
    gtk_list_box_insert(GTK_LIST_BOX(listWidget), item, -1);
    gtk_widget_show_all(listWidget);
}

void clearList(GtkWidget *listWidget) {
    GList *children = gtk_container_get_children(GTK_CONTAINER(listWidget));
    for (GList *item = children; item != nullptr; item = item->next) gtk_widget_destroy(GTK_WIDGET(item->data));
    g_list_free(children);
}

std::string text(GtkWidget *widget) { return gtk_entry_get_text(GTK_ENTRY(widget)); }

int integer(GtkWidget *widget, const char *fieldName) {
    std::string value = text(widget);
    if (value.empty()) throw std::invalid_argument(std::string("Ingrese: ") + fieldName + ".");
    size_t position = 0;
    int result;
    try { result = std::stoi(value, &position); }
    catch (...) { throw std::invalid_argument(std::string("El campo ") + fieldName + " debe ser numérico."); }
    if (position != value.size()) throw std::invalid_argument(std::string("El campo ") + fieldName + " debe ser numérico.");
    return result;
}

void message(GtkWidget *parent, const std::string &title, const std::string &body, GtkMessageType type) {
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent), GTK_DIALOG_MODAL, type, GTK_BUTTONS_OK, "%s", body.c_str());
    gtk_window_set_title(GTK_WINDOW(dialog), title.c_str());
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

}
