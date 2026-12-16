#include "union_find_view.h"

#include "../../union_find/union_find.h"
#include "../ui.h"

#include <cairo.h>

#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

struct Page {
    GtkWidget *window;
    GtkWidget *rootStack;
    GtkWidget *internalStack;
    GtkWidget *size, *example, *from, *to, *queryFrom, *queryTo;
    GtkWidget *connections, *networkCount, *result, *drawing;
    int computers = 0;
    std::vector<std::pair<int, int>> edges;
};

void setLabel(GtkWidget *widget, const std::string &value) { gtk_label_set_text(GTK_LABEL(widget), value.c_str()); }
void clear(GtkWidget *widget) { gtk_entry_set_text(GTK_ENTRY(widget), ""); }
bool valid(int node, int size) { return node >= 0 && node < size; }

std::vector<std::pair<int, int>> exampleEdges(int example) {
    if (example == 1) return {{0, 1}, {1, 2}, {3, 4}};
    if (example == 2) return {{0, 1}, {1, 2}, {2, 3}, {4, 5}, {6, 7}};
    if (example == 3) return {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {6, 7}, {7, 8}, {8, 9}};
    return {};
}

int exampleSize(int example) { return example == 1 ? 6 : example == 2 ? 8 : example == 3 ? 10 : 0; }

void back(GtkWidget *, gpointer data) { gtk_stack_set_visible_child_name(GTK_STACK(data), "menu"); }

void draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    auto *page = static_cast<Page *>(data); GtkAllocation allocation; gtk_widget_get_allocation(widget, &allocation);
    const double width = allocation.width, height = allocation.height; cairo_set_source_rgb(cr, 0.97, 0.98, 1.0); cairo_paint(cr);
    if (page->computers == 0) return;
    const int visible = std::min(page->computers, 40); const double cx = width / 2.0, cy = height / 2.0, radius = std::min(width, height) * 0.34;
    auto point = [&](int node) { double angle = 2.0 * G_PI * node / visible - G_PI / 2.0; return std::pair<double, double>{cx + radius * std::cos(angle), cy + radius * std::sin(angle)}; };
    cairo_set_line_width(cr, 2.0); cairo_set_source_rgb(cr, 0.55, 0.62, 0.75);
    for (const auto &[from, to] : page->edges) if (from < visible && to < visible) { auto a = point(from), b = point(to); cairo_move_to(cr, a.first, a.second); cairo_line_to(cr, b.first, b.second); cairo_stroke(cr); }
    int queryA = -1, queryB = -1; try { queryA = ui::integer(page->queryFrom, "A"); queryB = ui::integer(page->queryTo, "B"); } catch (...) {}
    for (int node = 0; node < visible; ++node) {
        auto [x, y] = point(node); bool selected = node == queryA || node == queryB;
        cairo_set_source_rgb(cr, selected ? 0.88 : 0.20, selected ? 0.34 : 0.48, selected ? 0.30 : 0.85); cairo_arc(cr, x, y, 18, 0, 2 * G_PI); cairo_fill(cr);
        cairo_set_source_rgb(cr, 1, 1, 1); cairo_move_to(cr, x - 5, y + 5); cairo_show_text(cr, std::to_string(node).c_str());
    }
    if (page->computers > visible) { cairo_set_source_rgb(cr, 0.15, 0.15, 0.15); cairo_move_to(cr, 12, height - 12); cairo_show_text(cr, "Vista parcial: use los contadores para grafos grandes."); }
}

void refresh(Page *page) {
    if (page->computers > 0) {
        auto summary = union_find::solve(page->computers, page->edges, 0, 0);
        setLabel(page->networkCount, "Redes actuales: " + std::to_string(summary.networkCount));
    }
    gtk_widget_queue_draw(page->drawing);
}

void createNetwork(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        int selectedExample = gtk_combo_box_get_active(GTK_COMBO_BOX(page->example));
        page->computers = selectedExample > 0 ? exampleSize(selectedExample) : ui::integer(page->size, "cantidad de computadoras");
        if (page->computers <= 0) throw std::invalid_argument("La cantidad debe ser positiva.");
        page->edges = exampleEdges(selectedExample); ui::clearList(page->connections); for (const auto &[from, to] : page->edges) ui::addListItem(page->connections, "Computadora " + std::to_string(from) + " ↔ " + std::to_string(to)); setLabel(page->networkCount, "Redes actuales: " + std::to_string(page->computers)); setLabel(page->result, selectedExample > 0 ? "Caso cargado. Puede agregar más conexiones o verificar A y B." : "Agregue conexiones o configure una consulta.");
        gtk_stack_set_visible_child_name(GTK_STACK(page->internalStack), "workspace"); refresh(page);
    } catch (const std::exception &error) { ui::message(page->window, "Datos inválidos", error.what()); }
}

void addConnection(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        int from = ui::integer(page->from, "origen"), to = ui::integer(page->to, "destino");
        if (!valid(from, page->computers) || !valid(to, page->computers)) throw std::invalid_argument("Los nodos deben estar entre 0 y N-1.");
        page->edges.push_back({from, to}); ui::addListItem(page->connections, "Computadora " + std::to_string(from) + " ↔ " + std::to_string(to)); clear(page->from); clear(page->to); refresh(page);
    } catch (const std::exception &error) { ui::message(page->window, "Conexión inválida", error.what()); }
}

void verify(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        int from = ui::integer(page->queryFrom, "computadora A"), to = ui::integer(page->queryTo, "computadora B");
        auto result = union_find::solve(page->computers, page->edges, from, to); std::ostringstream text;
        text << (result.sameNetwork ? "Sí" : "No") << ": " << from << " y " << to << (result.sameNetwork ? " están" : " no están") << " en la misma red.\nRedes actuales: " << result.networkCount;
        setLabel(page->result, text.str()); gtk_widget_queue_draw(page->drawing);
    } catch (const std::exception &error) { ui::message(page->window, "Consulta inválida", error.what()); }
}

}

GtkWidget *createUnionFindView(GtkWidget *window, GtkWidget *rootStack) {
    auto *page = new Page{}; page->window = window; page->rootStack = rootStack; page->internalStack = gtk_stack_new();
    GtkWidget *root = ui::verticalBox(); gtk_container_set_border_width(GTK_CONTAINER(root), 14);
    GtkWidget *header = ui::grid(); gtk_grid_attach(GTK_GRID(header), ui::button("← Menú", G_CALLBACK(back), rootStack), 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(header), ui::label("Union-Find / DSU"), 1, 0, 1, 1); ui::add(root, header);

    GtkWidget *setup = ui::verticalBox(); ui::add(setup, ui::label("Pantalla 1 · indique N manualmente o cargue un caso pequeño de ejemplo.")); GtkWidget *setupGrid = ui::grid(); page->size = ui::entry("Ejemplo: 6"); ui::row(setupGrid, 0, "Cantidad N:", page->size); page->example = gtk_combo_box_text_new(); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Manual"); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Ejemplo: 3 redes pequeñas"); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Ejemplo: 3 componentes"); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Ejemplo: red conectada"); gtk_combo_box_set_active(GTK_COMBO_BOX(page->example), 0); ui::row(setupGrid, 1, "Caso prehecho:", page->example); ui::add(setup, setupGrid); ui::add(setup, ui::button("Crear red →", G_CALLBACK(createNetwork), page)); gtk_stack_add_named(GTK_STACK(page->internalStack), setup, "setup");

    GtkWidget *workspace = ui::verticalBox(); ui::add(workspace, ui::label("Pantalla 2 · agregue conexiones y observe cómo disminuye la cantidad de redes."));
    GtkWidget *body = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12); GtkWidget *left = ui::verticalBox(); GtkWidget *right = ui::verticalBox();
    GtkWidget *addGrid = ui::grid(); page->from = ui::entry("Origen"); page->to = ui::entry("Destino"); gtk_grid_attach(GTK_GRID(addGrid), page->from, 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(addGrid), page->to, 1, 0, 1, 1); gtk_grid_attach(GTK_GRID(addGrid), ui::button("＋ Agregar conexión", G_CALLBACK(addConnection), page), 2, 0, 1, 1); ui::add(left, addGrid);
    page->connections = ui::list(); ui::add(left, ui::label("Conexiones:")); ui::add(left, ui::scrolled(page->connections, 150), TRUE);
    page->drawing = gtk_drawing_area_new(); gtk_widget_set_size_request(page->drawing, 420, 300); g_signal_connect(page->drawing, "draw", G_CALLBACK(draw), page); ui::add(right, ui::label("Vista de la red:")); ui::add(right, page->drawing, TRUE);
    page->networkCount = ui::label("Redes actuales: -"); ui::add(right, page->networkCount);
    GtkWidget *query = ui::grid(); page->queryFrom = ui::entry("A"); page->queryTo = ui::entry("B"); gtk_grid_attach(GTK_GRID(query), page->queryFrom, 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(query), page->queryTo, 1, 0, 1, 1); gtk_grid_attach(GTK_GRID(query), ui::button("🔎 Verificar A y B", G_CALLBACK(verify), page), 2, 0, 1, 1); ui::add(right, ui::label("Elija las dos computadoras que desea verificar:")); ui::add(right, query); page->result = ui::label("El resultado aparecerá aquí."); ui::add(right, page->result);
    gtk_box_pack_start(GTK_BOX(body), left, TRUE, TRUE, 0); gtk_box_pack_start(GTK_BOX(body), right, TRUE, TRUE, 0); ui::add(workspace, body, TRUE); gtk_stack_add_named(GTK_STACK(page->internalStack), workspace, "workspace");
    ui::add(root, page->internalStack, TRUE); gtk_stack_set_visible_child_name(GTK_STACK(page->internalStack), "setup"); return root;
}
