#include "ui/dijkstra/dijkstra_view.h"
#include "ui/programacion_dinamica/programacion_dinamica_view.h"
#include "ui/union_find/union_find_view.h"
#include "ui/ui.h"

#include <gtk/gtk.h>

namespace {

enum class Module { UnionFind, ProgramacionDinamica, Dijkstra };
struct Navigation { GtkWidget *stack; Module module; };

void openModule(GtkWidget *, gpointer data) {
    auto *navigation = static_cast<Navigation *>(data); const char *name = "menu";
    switch (navigation->module) {
        case Module::UnionFind: name = "union-find"; break;
        case Module::ProgramacionDinamica: name = "programacion-dinamica"; break;
        case Module::Dijkstra: name = "dijkstra"; break;
    }
    gtk_stack_set_visible_child_name(GTK_STACK(navigation->stack), name);
}

GtkWidget *menu(GtkWidget *stack) {
    auto *unionNavigation = new Navigation{stack, Module::UnionFind}; auto *dynamicNavigation = new Navigation{stack, Module::ProgramacionDinamica}; auto *dijkstraNavigation = new Navigation{stack, Module::Dijkstra};
    GtkWidget *box = ui::verticalBox(14); gtk_container_set_border_width(GTK_CONTAINER(box), 32); GtkWidget *title = ui::label("Proyecto de algoritmos"); gtk_label_set_justify(GTK_LABEL(title), GTK_JUSTIFY_CENTER); ui::add(box, title); ui::add(box, ui::label("Seleccione un módulo. Cada pantalla permite construir los datos paso a paso y observar el algoritmo."));
    GtkWidget *buttons = ui::verticalBox(10); ui::add(buttons, ui::iconButton("Union-Find / DSU", "network-wired", G_CALLBACK(openModule), unionNavigation)); ui::add(buttons, ui::iconButton("Programación dinámica", "view-list", G_CALLBACK(openModule), dynamicNavigation)); ui::add(buttons, ui::iconButton("Dijkstra", "system-search", G_CALLBACK(openModule), dijkstraNavigation)); ui::add(box, buttons, TRUE); return box;
}

void activate(GtkApplication *application, gpointer) {
    GtkWidget *window = gtk_application_window_new(application); gtk_window_set_title(GTK_WINDOW(window), "Proyecto de algoritmos"); gtk_window_set_default_size(GTK_WINDOW(window), 1100, 720);
    GtkWidget *stack = gtk_stack_new(); gtk_stack_set_transition_type(GTK_STACK(stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT); gtk_stack_add_named(GTK_STACK(stack), menu(stack), "menu");
    gtk_stack_add_named(GTK_STACK(stack), createUnionFindView(window, stack), "union-find"); gtk_stack_add_named(GTK_STACK(stack), createProgramacionDinamicaView(window, stack), "programacion-dinamica"); gtk_stack_add_named(GTK_STACK(stack), createDijkstraView(window, stack), "dijkstra");
    gtk_container_add(GTK_CONTAINER(window), stack); gtk_widget_show_all(window); gtk_stack_set_visible_child_name(GTK_STACK(stack), "menu");
}

}

int main(int argc, char **argv) {
    GtkApplication *application = gtk_application_new("com.proyecto.algoritmos", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(application, "activate", G_CALLBACK(activate), nullptr);
    int status = g_application_run(G_APPLICATION(application), argc, argv);
    g_object_unref(application);
    return status;
}
