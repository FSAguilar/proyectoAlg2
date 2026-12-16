#include "dijkstra_view.h"

#include "../../dijkstra/dijkstra.h"
#include "../ui.h"

#include <cairo.h>

#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Page {
    GtkWidget *window, *rootStack, *internalStack;
    GtkWidget *nodes, *example, *from, *to, *normal, *reduced, *source, *destination, *cables, *count, *result, *drawing;
    int nodeCount = 0;
    std::vector<dijkstra::Cable> graph;
    std::vector<int> path;
};

std::vector<dijkstra::Cable> exampleCables(int example) {
    if (example == 1) return {{0, 1, 10, 6}, {0, 2, 3, 2}, {2, 1, 4, 3}, {1, 3, 2, 1}, {2, 3, 8, 5}, {3, 4, 7, 4}};
    if (example == 2) return {{0, 1, 8, 3}, {0, 2, 5, 2}, {1, 3, 6, 1}, {2, 3, 4, 2}, {3, 4, 9, 3}, {4, 5, 2, 1}, {1, 5, 20, 8}};
    return {};
}

int exampleNodes(int example) { return example == 1 ? 5 : example == 2 ? 6 : 0; }

void setLabel(GtkWidget *widget, const std::string &value) { gtk_label_set_text(GTK_LABEL(widget), value.c_str()); }
void clear(GtkWidget *widget) { gtk_entry_set_text(GTK_ENTRY(widget), ""); }
bool valid(int node, int size) { return node >= 0 && node < size; }
void back(GtkWidget *, gpointer data) { gtk_stack_set_visible_child_name(GTK_STACK(data), "menu"); }

void draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    auto *page = static_cast<Page *>(data); GtkAllocation area; gtk_widget_get_allocation(widget, &area); cairo_set_source_rgb(cr, 0.97, 0.98, 1.0); cairo_paint(cr);
    if (page->nodeCount == 0) return;
    const int visible = std::min(page->nodeCount, 40); const double cx = area.width / 2.0, cy = area.height / 2.0, radius = std::min(area.width, area.height) * 0.34;
    auto point = [&](int node) { double angle = 2.0 * G_PI * node / visible - G_PI / 2.0; return std::pair<double, double>{cx + radius * std::cos(angle), cy + radius * std::sin(angle)}; };
    auto isPathEdge = [&](int from, int to) { for (size_t i = 1; i < page->path.size(); ++i) if ((page->path[i - 1] == from && page->path[i] == to) || (page->path[i - 1] == to && page->path[i] == from)) return true; return false; };
    for (const auto &cable : page->graph) if (cable.from < visible && cable.to < visible) { auto a = point(cable.from), b = point(cable.to); cairo_set_line_width(cr, isPathEdge(cable.from, cable.to) ? 5.0 : 1.5); cairo_set_source_rgb(cr, isPathEdge(cable.from, cable.to) ? 0.90 : 0.55, isPathEdge(cable.from, cable.to) ? 0.30 : 0.62, 0.25); cairo_move_to(cr, a.first, a.second); cairo_line_to(cr, b.first, b.second); cairo_stroke(cr); }
    for (int node = 0; node < visible; ++node) { auto [x, y] = point(node); bool highlighted = std::find(page->path.begin(), page->path.end(), node) != page->path.end(); cairo_set_source_rgb(cr, highlighted ? 0.88 : 0.22, highlighted ? 0.45 : 0.52, highlighted ? 0.18 : 0.82); cairo_arc(cr, x, y, 18, 0, 2 * G_PI); cairo_fill(cr); cairo_set_source_rgb(cr, 1, 1, 1); cairo_move_to(cr, x - 5, y + 5); cairo_show_text(cr, std::to_string(node).c_str()); }
    if (page->nodeCount > visible) { cairo_set_source_rgb(cr, 0.15, 0.15, 0.15); cairo_move_to(cr, 12, area.height - 12); cairo_show_text(cr, "Vista parcial: el algoritmo admite grafos grandes."); }
}

void configure(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        int selectedExample = gtk_combo_box_get_active(GTK_COMBO_BOX(page->example)); auto preset = exampleCables(selectedExample); page->nodeCount = selectedExample > 0 ? exampleNodes(selectedExample) : ui::integer(page->nodes, "cantidad de nodos"); if (page->nodeCount <= 0) throw std::invalid_argument("La cantidad debe ser positiva.");
        page->graph = preset; page->path.clear(); ui::clearList(page->cables); for (const auto &cable : page->graph) ui::addListItem(page->cables, "Cable " + std::to_string(cable.from) + " ↔ " + std::to_string(cable.to) + " · normal " + std::to_string(cable.normalWeight) + " · reducido " + std::to_string(cable.reducedWeight)); setLabel(page->count, "Cables: " + std::to_string(page->graph.size())); setLabel(page->result, selectedExample > 0 ? "Caso cargado. Puede agregar cables o calcular directamente." : "Agregue cables. Cada uno puede reducirse o no durante la búsqueda."); gtk_stack_set_visible_child_name(GTK_STACK(page->internalStack), "workspace"); gtk_widget_queue_draw(page->drawing);
    } catch (const std::exception &error) { ui::message(page->window, "Datos inválidos", error.what()); }
}

void addCable(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        int from = ui::integer(page->from, "origen"), to = ui::integer(page->to, "destino"), normal = ui::integer(page->normal, "peso normal"), reduced = ui::integer(page->reduced, "peso reducido");
        if (!valid(from, page->nodeCount) || !valid(to, page->nodeCount)) throw std::invalid_argument("Los nodos deben estar entre 0 y N-1.");
        if (normal < 0 || reduced < 0) throw std::invalid_argument("Los pesos no pueden ser negativos.");
        page->graph.push_back({from, to, normal, reduced}); ui::addListItem(page->cables, "Cable " + std::to_string(from) + " ↔ " + std::to_string(to) + " · normal " + std::to_string(normal) + " · reducido " + std::to_string(reduced)); setLabel(page->count, "Cables: " + std::to_string(page->graph.size())); clear(page->from); clear(page->to); clear(page->normal); clear(page->reduced); gtk_widget_queue_draw(page->drawing);
    } catch (const std::exception &error) { ui::message(page->window, "Cable inválido", error.what()); }
}

void solve(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        int source = ui::integer(page->source, "origen de búsqueda"), destination = ui::integer(page->destination, "destino de búsqueda"); page->path.clear(); auto result = dijkstra::solve(page->nodeCount, page->graph, source, destination, 10);
        if (!result.reachable) { setLabel(page->result, "No existe un camino."); gtk_widget_queue_draw(page->drawing); return; }
        page->path = result.path; std::ostringstream text; text << "Distancia mínima: " << result.distance << "\nReducciones utilizadas: " << result.reductionsUsed << " / 10\nCamino: "; for (size_t i = 0; i < result.path.size(); ++i) { if (i) text << " → "; text << result.path[i]; } setLabel(page->result, text.str()); gtk_widget_queue_draw(page->drawing);
    } catch (const std::exception &error) { ui::message(page->window, "No se puede resolver", error.what()); }
}

}

GtkWidget *createDijkstraView(GtkWidget *window, GtkWidget *rootStack) {
    auto *page = new Page{}; page->window = window; page->rootStack = rootStack; page->internalStack = gtk_stack_new(); GtkWidget *root = ui::verticalBox(); gtk_container_set_border_width(GTK_CONTAINER(root), 14);
    GtkWidget *header = ui::grid(); gtk_grid_attach(GTK_GRID(header), ui::button("← Menú", G_CALLBACK(back), rootStack), 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(header), ui::label("Dijkstra con hasta 10 reducciones"), 1, 0, 1, 1); ui::add(root, header);
    GtkWidget *setup = ui::verticalBox(); ui::add(setup, ui::label("Pantalla 1 · indique N manualmente o cargue un grafo pequeño de ejemplo.")); GtkWidget *setupGrid = ui::grid(); page->nodes = ui::entry("Ejemplo: 5"); ui::row(setupGrid, 0, "Cantidad de nodos:", page->nodes); page->example = gtk_combo_box_text_new(); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Manual"); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Ejemplo: camino de 5 nodos"); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Ejemplo: camino de 6 nodos"); gtk_combo_box_set_active(GTK_COMBO_BOX(page->example), 0); ui::row(setupGrid, 1, "Caso prehecho:", page->example); ui::add(setup, setupGrid); ui::add(setup, ui::button("Crear grafo →", G_CALLBACK(configure), page)); gtk_stack_add_named(GTK_STACK(page->internalStack), setup, "setup");
    GtkWidget *workspace = ui::verticalBox(); ui::add(workspace, ui::label("Pantalla 2 · agregue cables. Dijkstra decidirá cuáles de ellos conviene reducir, con máximo 10 reducciones.")); GtkWidget *body = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12); GtkWidget *left = ui::verticalBox(); GtkWidget *right = ui::verticalBox();
    GtkWidget *cable = ui::grid(); page->from = ui::entry("Origen"); page->to = ui::entry("Destino"); page->normal = ui::entry("Peso normal"); page->reduced = ui::entry("Peso reducido"); gtk_grid_attach(GTK_GRID(cable), page->from, 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), page->to, 1, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), page->normal, 2, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), page->reduced, 3, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), ui::button("＋ Agregar cable", G_CALLBACK(addCable), page), 4, 0, 1, 1); ui::add(left, cable); page->count = ui::label("Cables: 0"); ui::add(left, page->count); page->cables = ui::list(); ui::add(left, ui::scrolled(page->cables, 210), TRUE); gtk_box_pack_start(GTK_BOX(body), left, TRUE, TRUE, 0);
    page->drawing = gtk_drawing_area_new(); gtk_widget_set_size_request(page->drawing, 450, 290); g_signal_connect(page->drawing, "draw", G_CALLBACK(draw), page); ui::add(right, ui::label("Grafo y camino encontrado:")); ui::add(right, page->drawing, TRUE); GtkWidget *query = ui::grid(); page->source = ui::entry("Origen"); page->destination = ui::entry("Destino"); gtk_grid_attach(GTK_GRID(query), page->source, 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(query), page->destination, 1, 0, 1, 1); gtk_grid_attach(GTK_GRID(query), ui::button("🔎 Calcular camino", G_CALLBACK(solve), page), 2, 0, 1, 1); ui::add(right, query); page->result = ui::label("El resultado aparecerá aquí."); ui::add(right, page->result); gtk_box_pack_start(GTK_BOX(body), right, TRUE, TRUE, 0);
    ui::add(workspace, body, TRUE); gtk_stack_add_named(GTK_STACK(page->internalStack), workspace, "workspace"); ui::add(root, page->internalStack, TRUE); gtk_stack_set_visible_child_name(GTK_STACK(page->internalStack), "setup"); return root;
}
