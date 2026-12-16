#pragma once

#include <gtk/gtk.h>

#include <string>

namespace ui {

GtkWidget *label(const char *text);
GtkWidget *entry(const char *placeholder = "");
GtkWidget *button(const char *text, GCallback callback, gpointer data);
GtkWidget *iconButton(const char *text, const char *iconName, GCallback callback, gpointer data);
GtkWidget *list();
GtkWidget *scrolled(GtkWidget *child, int height = 130);
GtkWidget *verticalBox(int spacing = 8);
GtkWidget *grid(int rowSpacing = 7, int columnSpacing = 8);
void row(GtkWidget *grid, int row, const char *caption, GtkWidget *widget);
void add(GtkWidget *box, GtkWidget *widget, bool expand = false);
void addListItem(GtkWidget *list, const std::string &text);
void clearList(GtkWidget *list);
std::string text(GtkWidget *widget);
int integer(GtkWidget *widget, const char *fieldName);
void message(GtkWidget *parent, const std::string &title, const std::string &body, GtkMessageType type = GTK_MESSAGE_ERROR);

}
