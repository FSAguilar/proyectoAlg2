#include "dijkstra/dijkstra.h"
#include "programacion_dinamica/programacion_dinamica.h"
#include "union_find/union_find.h"
#include "ui/ui.h"

#include <array>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

void setResult(GtkWidget *result, const std::string &value) { gtk_label_set_text(GTK_LABEL(result), value.c_str()); }
void resetEntry(GtkWidget *widget) { gtk_entry_set_text(GTK_ENTRY(widget), ""); }
bool validNode(int node, int size) { return node >= 0 && node < size; }

struct UnionFindPage {
    GtkWidget *window, *size, *from, *to, *queryFrom, *queryTo, *target, *createButton, *addButton, *solveButton, *connections, *result;
    int computers = 0;
    std::vector<std::pair<int, int>> edges;
};

void createUnionFind(GtkWidget *, gpointer data) {
    auto *page = static_cast<UnionFindPage *>(data);
    try {
        page->computers = ui::integer(page->size, "cantidad de computadoras");
        if (page->computers <= 0) throw std::invalid_argument("La cantidad de computadoras debe ser positiva.");
        page->edges.clear(); ui::clearList(page->connections);
        gtk_widget_set_sensitive(page->addButton, TRUE); gtk_widget_set_sensitive(page->solveButton, TRUE);
        setResult(page->result, "Red creada. Ahora agregue conexiones y presione Resolver.");
    } catch (const std::exception &error) { ui::message(page->window, "Datos inválidos", error.what()); }
}

void addUnionConnection(GtkWidget *, gpointer data) {
    auto *page = static_cast<UnionFindPage *>(data);
    try {
        int from = ui::integer(page->from, "origen"); int to = ui::integer(page->to, "destino");
        if (!validNode(from, page->computers) || !validNode(to, page->computers)) throw std::invalid_argument("Los nodos deben estar entre 0 y N-1.");
        page->edges.push_back({from, to}); ui::addListItem(page->connections, "Computadora " + std::to_string(from) + " ↔ " + std::to_string(to));
        resetEntry(page->from); resetEntry(page->to);
    } catch (const std::exception &error) { ui::message(page->window, "Conexión inválida", error.what()); }
}

void solveUnionFind(GtkWidget *, gpointer data) {
    auto *page = static_cast<UnionFindPage *>(data);
    try {
        int from = ui::integer(page->queryFrom, "computadora A"); int to = ui::integer(page->queryTo, "computadora B"); int target = ui::integer(page->target, "computadora objetivo");
        auto result = union_find::solve(page->computers, page->edges, from, to, target);
        std::ostringstream text;
        text << (result.sameNetwork ? "Sí" : "No") << ": las computadoras " << from << " y " << to << (result.sameNetwork ? " están" : " no están") << " en la misma red.\nConectadas a " << target << ": ";
        for (size_t i = 0; i < result.connectedComputers.size(); ++i) { if (i) text << ", "; text << result.connectedComputers[i]; }
        text << "\nTotal: " << result.connectedComputers.size(); setResult(page->result, text.str());
    } catch (const std::exception &error) { ui::message(page->window, "No se puede resolver", error.what()); }
}

struct DynamicPage {
    GtkWidget *window, *days, *activityA, *activityB, *activityC, *addButton, *solveButton, *entries, *result;
    int expectedDays = 0;
    std::vector<std::array<int, 3>> happiness;
};

void createDynamic(GtkWidget *, gpointer data) {
    auto *page = static_cast<DynamicPage *>(data);
    try {
        page->expectedDays = ui::integer(page->days, "cantidad de días");
        if (page->expectedDays <= 0) throw std::invalid_argument("La cantidad de días debe ser positiva.");
        page->happiness.clear(); ui::clearList(page->entries); gtk_widget_set_sensitive(page->addButton, TRUE); gtk_widget_set_sensitive(page->solveButton, TRUE);
        setResult(page->result, "Días configurados. Agregue los valores de felicidad de cada día.");
    } catch (const std::exception &error) { ui::message(page->window, "Datos inválidos", error.what()); }
}

void addDynamicDay(GtkWidget *, gpointer data) {
    auto *page = static_cast<DynamicPage *>(data);
    try {
        if (static_cast<int>(page->happiness.size()) >= page->expectedDays) throw std::invalid_argument("Ya agregó todos los días configurados.");
        std::array<int, 3> values{ui::integer(page->activityA, "felicidad A"), ui::integer(page->activityB, "felicidad B"), ui::integer(page->activityC, "felicidad C")};
        page->happiness.push_back(values); int day = page->happiness.size();
        ui::addListItem(page->entries, "Día " + std::to_string(day) + ": A=" + std::to_string(values[0]) + ", B=" + std::to_string(values[1]) + ", C=" + std::to_string(values[2]));
        resetEntry(page->activityA); resetEntry(page->activityB); resetEntry(page->activityC);
    } catch (const std::exception &error) { ui::message(page->window, "Día inválido", error.what()); }
}

void solveDynamic(GtkWidget *, gpointer data) {
    auto *page = static_cast<DynamicPage *>(data);
    try {
        if (static_cast<int>(page->happiness.size()) != page->expectedDays) throw std::invalid_argument("Agregue exactamente todos los días antes de resolver.");
        auto result = programacion_dinamica::solve(page->happiness); const char *names[] = {"A", "B", "C"}; std::ostringstream text;
        text << "Felicidad máxima: " << result.maximumHappiness << "\nSecuencia: ";
        for (size_t i = 0; i < result.activities.size(); ++i) { if (i) text << " → "; text << names[result.activities[i]]; }
        setResult(page->result, text.str());
    } catch (const std::exception &error) { ui::message(page->window, "No se puede resolver", error.what()); }
}

struct DijkstraPage {
    GtkWidget *window, *nodes, *from, *to, *normal, *reduced, *mode, *source, *destination, *createButton, *addButton, *solveButton, *cables, *result;
    int nodeCount = 0;
    std::vector<dijkstra::Cable> graph;
};

void createDijkstra(GtkWidget *, gpointer data) {
    auto *page = static_cast<DijkstraPage *>(data);
    try {
        page->nodeCount = ui::integer(page->nodes, "cantidad de nodos");
        if (page->nodeCount < 1 || page->nodeCount > 10) throw std::invalid_argument("La cantidad de nodos debe estar entre 1 y 10.");
        page->graph.clear(); ui::clearList(page->cables); gtk_widget_set_sensitive(page->addButton, TRUE); gtk_widget_set_sensitive(page->solveButton, TRUE);
        setResult(page->result, "Grafo configurado. Agregue cables y luego indique origen y destino.");
    } catch (const std::exception &error) { ui::message(page->window, "Datos inválidos", error.what()); }
}

void addDijkstraCable(GtkWidget *, gpointer data) {
    auto *page = static_cast<DijkstraPage *>(data);
    try {
        int from = ui::integer(page->from, "origen"); int to = ui::integer(page->to, "destino"); int normal = ui::integer(page->normal, "peso normal"); int reduced = ui::integer(page->reduced, "peso reducido");
        if (!validNode(from, page->nodeCount) || !validNode(to, page->nodeCount)) throw std::invalid_argument("Los nodos deben estar entre 0 y N-1.");
        if (normal < 0 || reduced < 0) throw std::invalid_argument("Los pesos no pueden ser negativos.");
        bool useReduced = gtk_combo_box_get_active(GTK_COMBO_BOX(page->mode)) == 1;
        page->graph.push_back({from, to, normal, reduced, useReduced});
        ui::addListItem(page->cables, "Cable " + std::to_string(from) + " ↔ " + std::to_string(to) + " | peso " + std::to_string(useReduced ? reduced : normal));
        resetEntry(page->from); resetEntry(page->to); resetEntry(page->normal); resetEntry(page->reduced);
    } catch (const std::exception &error) { ui::message(page->window, "Cable inválido", error.what()); }
}

void solveDijkstra(GtkWidget *, gpointer data) {
    auto *page = static_cast<DijkstraPage *>(data);
    try {
        int source = ui::integer(page->source, "origen de búsqueda"); int destination = ui::integer(page->destination, "destino de búsqueda");
        auto result = dijkstra::solve(page->nodeCount, page->graph, source, destination);
        if (!result.reachable) { setResult(page->result, "No existe un camino entre el origen y el destino."); return; }
        std::ostringstream text; text << "Distancia mínima: " << result.distance << "\nCamino: ";
        for (size_t i = 0; i < result.path.size(); ++i) { if (i) text << " → "; text << result.path[i]; }
        setResult(page->result, text.str());
    } catch (const std::exception &error) { ui::message(page->window, "No se puede resolver", error.what()); }
}

GtkWidget *section(const char *title, const char *description) {
    GtkWidget *box = ui::verticalBox(5); ui::add(box, ui::label(title)); ui::add(box, ui::label(description)); return box;
}

GtkWidget *buildUnionFindPage(GtkWidget *window) {
    auto *page = new UnionFindPage{}; page->window = window; GtkWidget *box = ui::verticalBox(); gtk_container_set_border_width(GTK_CONTAINER(box), 14);
    ui::add(box, section("Union-Find / DSU", "Primero indique N y pulse Crear red. Después agregue conexiones con el botón correspondiente."));
    GtkWidget *setup = ui::grid(); page->size = ui::entry("Ejemplo: 6"); ui::row(setup, 0, "Cantidad N:", page->size); page->createButton = ui::button("Crear red", G_CALLBACK(createUnionFind), page); gtk_grid_attach(GTK_GRID(setup), page->createButton, 2, 0, 1, 1); ui::add(box, setup);
    GtkWidget *add = ui::grid(); page->from = ui::entry("Origen"); page->to = ui::entry("Destino"); ui::row(add, 0, "Nueva conexión:", page->from); gtk_grid_attach(GTK_GRID(add), page->to, 2, 0, 1, 1); page->addButton = ui::button("Agregar conexión", G_CALLBACK(addUnionConnection), page); gtk_grid_attach(GTK_GRID(add), page->addButton, 3, 0, 1, 1); gtk_widget_set_sensitive(page->addButton, FALSE); ui::add(box, add);
    page->connections = ui::list(); ui::add(box, ui::label("Conexiones agregadas:")); ui::add(box, ui::scrolled(page->connections));
    GtkWidget *query = ui::grid(); page->queryFrom = ui::entry("A"); page->queryTo = ui::entry("B"); page->target = ui::entry("Objetivo"); ui::row(query, 0, "Consultar A y B:", page->queryFrom); gtk_grid_attach(GTK_GRID(query), page->queryTo, 2, 0, 1, 1); gtk_grid_attach(GTK_GRID(query), page->target, 3, 0, 1, 1); page->solveButton = ui::button("Resolver red", G_CALLBACK(solveUnionFind), page); gtk_grid_attach(GTK_GRID(query), page->solveButton, 4, 0, 1, 1); gtk_widget_set_sensitive(page->solveButton, FALSE); ui::add(box, query);
    page->result = ui::label("El resultado aparecerá aquí."); ui::add(box, page->result, TRUE); return box;
}

GtkWidget *buildDynamicPage(GtkWidget *window) {
    auto *page = new DynamicPage{}; page->window = window; GtkWidget *box = ui::verticalBox(); gtk_container_set_border_width(GTK_CONTAINER(box), 14);
    ui::add(box, section("Programación dinámica", "Configure los días. Luego agregue una fila con la felicidad de A, B y C para cada día."));
    GtkWidget *setup = ui::grid(); page->days = ui::entry("Ejemplo: 4"); ui::row(setup, 0, "Cantidad de días:", page->days); page->addButton = ui::button("Agregar día", G_CALLBACK(addDynamicDay), page); gtk_grid_attach(GTK_GRID(setup), page->addButton, 2, 0, 1, 1); page->solveButton = ui::button("Configurar días", G_CALLBACK(createDynamic), page); gtk_grid_attach(GTK_GRID(setup), page->solveButton, 3, 0, 1, 1); ui::add(box, setup);
    GtkWidget *values = ui::grid(); page->activityA = ui::entry("A"); page->activityB = ui::entry("B"); page->activityC = ui::entry("C"); ui::row(values, 0, "Felicidad del día:", page->activityA); gtk_grid_attach(GTK_GRID(values), page->activityB, 2, 0, 1, 1); gtk_grid_attach(GTK_GRID(values), page->activityC, 3, 0, 1, 1); gtk_widget_set_sensitive(page->addButton, FALSE); ui::add(box, values);
    page->entries = ui::list(); ui::add(box, ui::label("Días agregados:")); ui::add(box, ui::scrolled(page->entries));
    GtkWidget *actions = ui::grid(); GtkWidget *resolve = ui::button("Resolver felicidad máxima", G_CALLBACK(solveDynamic), page); gtk_grid_attach(GTK_GRID(actions), resolve, 0, 0, 1, 1); page->solveButton = resolve; gtk_widget_set_sensitive(page->solveButton, FALSE); ui::add(box, actions);
    page->result = ui::label("El resultado aparecerá aquí."); ui::add(box, page->result, TRUE); return box;
}

GtkWidget *buildDijkstraPage(GtkWidget *window) {
    auto *page = new DijkstraPage{}; page->window = window; GtkWidget *box = ui::verticalBox(); gtk_container_set_border_width(GTK_CONTAINER(box), 14);
    ui::add(box, section("Dijkstra", "Primero indique la cantidad de nodos. Después agregue cables con peso normal o reducido."));
    GtkWidget *setup = ui::grid(); page->nodes = ui::entry("Ejemplo: 5 (máximo 10)"); ui::row(setup, 0, "Cantidad de nodos:", page->nodes); page->createButton = ui::button("Crear grafo", G_CALLBACK(createDijkstra), page); gtk_grid_attach(GTK_GRID(setup), page->createButton, 2, 0, 1, 1); ui::add(box, setup);
    GtkWidget *cable = ui::grid(); page->from = ui::entry("Origen"); page->to = ui::entry("Destino"); page->normal = ui::entry("Peso normal"); page->reduced = ui::entry("Peso reducido"); page->mode = gtk_combo_box_text_new(); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->mode), "Usar normal"); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->mode), "Usar reducido"); gtk_combo_box_set_active(GTK_COMBO_BOX(page->mode), 0); page->addButton = ui::button("Agregar cable", G_CALLBACK(addDijkstraCable), page);
    gtk_grid_attach(GTK_GRID(cable), page->from, 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), page->to, 1, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), page->normal, 2, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), page->reduced, 3, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), page->mode, 4, 0, 1, 1); gtk_grid_attach(GTK_GRID(cable), page->addButton, 5, 0, 1, 1); gtk_widget_set_sensitive(page->addButton, FALSE); ui::add(box, cable);
    page->cables = ui::list(); ui::add(box, ui::label("Cables agregados:")); ui::add(box, ui::scrolled(page->cables));
    GtkWidget *query = ui::grid(); page->source = ui::entry("Origen"); page->destination = ui::entry("Destino"); ui::row(query, 0, "Buscar camino:", page->source); gtk_grid_attach(GTK_GRID(query), page->destination, 2, 0, 1, 1); page->solveButton = ui::button("Calcular camino mínimo", G_CALLBACK(solveDijkstra), page); gtk_grid_attach(GTK_GRID(query), page->solveButton, 3, 0, 1, 1); gtk_widget_set_sensitive(page->solveButton, FALSE); ui::add(box, query);
    page->result = ui::label("El resultado aparecerá aquí."); ui::add(box, page->result, TRUE); return box;
}

void activate(GtkApplication *application, gpointer) {
    GtkWidget *window = gtk_application_window_new(application); gtk_window_set_title(GTK_WINDOW(window), "Proyecto de algoritmos"); gtk_window_set_default_size(GTK_WINDOW(window), 980, 700);
    GtkWidget *notebook = gtk_notebook_new(); gtk_notebook_append_page(GTK_NOTEBOOK(notebook), buildUnionFindPage(window), ui::label("Union-Find")); gtk_notebook_append_page(GTK_NOTEBOOK(notebook), buildDynamicPage(window), ui::label("Programación dinámica")); gtk_notebook_append_page(GTK_NOTEBOOK(notebook), buildDijkstraPage(window), ui::label("Dijkstra"));
    gtk_container_add(GTK_CONTAINER(window), notebook); gtk_widget_show_all(window);
}

}

int main(int argc, char **argv) {
    GtkApplication *application = gtk_application_new("com.proyecto.algoritmos", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(application, "activate", G_CALLBACK(activate), nullptr);
    int status = g_application_run(G_APPLICATION(application), argc, argv);
    g_object_unref(application);
    return status;
}
