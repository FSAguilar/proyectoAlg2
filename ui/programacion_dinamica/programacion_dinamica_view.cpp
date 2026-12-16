#include "programacion_dinamica_view.h"

#include "../../programacion_dinamica/programacion_dinamica.h"
#include "../ui.h"

#include <algorithm>
#include <array>
#include <cairo.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Page {
    GtkWidget *window, *rootStack, *internalStack;
    GtkWidget *days, *example, *activityA, *activityB, *activityC, *entries, *progress, *result, *drawing;
    int expectedDays = 0;
    std::vector<std::array<int, 3>> happiness;
    std::vector<int> activities;
};

std::vector<std::array<int, 3>> exampleDays(int example) {
    if (example == 1) return {{10, 20, 30}, {20, 5, 15}, {15, 25, 10}, {30, 10, 20}};
    if (example == 2) return {{8, 16, 12}, {14, 4, 20}, {9, 18, 11}, {22, 7, 15}, {13, 21, 10}, {18, 6, 24}};
    return {};
}

void setLabel(GtkWidget *widget, const std::string &value) { gtk_label_set_text(GTK_LABEL(widget), value.c_str()); }
void clear(GtkWidget *widget) { gtk_entry_set_text(GTK_ENTRY(widget), ""); }
void back(GtkWidget *, gpointer data) { gtk_stack_set_visible_child_name(GTK_STACK(data), "menu"); }

void draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    auto *page = static_cast<Page *>(data); GtkAllocation area; gtk_widget_get_allocation(widget, &area);
    cairo_set_source_rgb(cr, 0.97, 0.98, 1.0); cairo_paint(cr);
    if (page->activities.empty()) return;
    const double column = area.width / static_cast<double>(page->activities.size());
    const char *colors[] = {"#4f81bd", "#70ad47", "#ed7d31"};
    for (size_t day = 0; day < page->activities.size(); ++day) {
        int activity = page->activities[day]; int value = page->happiness[day][activity]; double height = std::max(12.0, std::min(220.0, std::abs(value) * 2.0));
        GdkRGBA color; gdk_rgba_parse(&color, colors[activity]); cairo_set_source_rgba(cr, color.red, color.green, color.blue, 0.9); cairo_rectangle(cr, day * column + 8, area.height - height - 25, std::max(5.0, column - 16), height); cairo_fill(cr);
        cairo_set_source_rgb(cr, 0.1, 0.1, 0.1); cairo_move_to(cr, day * column + 10, area.height - 8); cairo_show_text(cr, ("D" + std::to_string(day + 1)).c_str());
    }
}

void configure(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        int selectedExample = gtk_combo_box_get_active(GTK_COMBO_BOX(page->example));
        auto preset = exampleDays(selectedExample);
        page->expectedDays = selectedExample > 0 ? static_cast<int>(preset.size()) : ui::integer(page->days, "cantidad de días");
        if (page->expectedDays <= 0) throw std::invalid_argument("La cantidad debe ser positiva.");
        page->happiness = preset; page->activities.clear(); ui::clearList(page->entries); for (size_t i = 0; i < page->happiness.size(); ++i) ui::addListItem(page->entries, "Día " + std::to_string(i + 1) + " · A " + std::to_string(page->happiness[i][0]) + " · B " + std::to_string(page->happiness[i][1]) + " · C " + std::to_string(page->happiness[i][2])); setLabel(page->progress, "Días agregados: " + std::to_string(page->happiness.size()) + " / " + std::to_string(page->expectedDays)); setLabel(page->result, selectedExample > 0 ? "Caso cargado. Puede agregar o resolver directamente." : "Agregue los valores de cada día."); gtk_stack_set_visible_child_name(GTK_STACK(page->internalStack), "workspace"); gtk_widget_queue_draw(page->drawing);
    } catch (const std::exception &error) { ui::message(page->window, "Datos inválidos", error.what()); }
}

void addDay(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        if (page->expectedDays == 0) throw std::invalid_argument("Primero configure la cantidad de días.");
        if (static_cast<int>(page->happiness.size()) >= page->expectedDays) throw std::invalid_argument("Ya agregó todos los días.");
        std::array<int, 3> values{ui::integer(page->activityA, "felicidad A"), ui::integer(page->activityB, "felicidad B"), ui::integer(page->activityC, "felicidad C")}; page->happiness.push_back(values);
        int day = page->happiness.size(); ui::addListItem(page->entries, "Día " + std::to_string(day) + " · A " + std::to_string(values[0]) + " · B " + std::to_string(values[1]) + " · C " + std::to_string(values[2])); setLabel(page->progress, "Días agregados: " + std::to_string(day) + " / " + std::to_string(page->expectedDays)); clear(page->activityA); clear(page->activityB); clear(page->activityC);
    } catch (const std::exception &error) { ui::message(page->window, "Día inválido", error.what()); }
}

void solve(GtkWidget *, gpointer data) {
    auto *page = static_cast<Page *>(data);
    try {
        if (static_cast<int>(page->happiness.size()) != page->expectedDays) throw std::invalid_argument("Agregue exactamente todos los días configurados.");
        auto result = programacion_dinamica::solve(page->happiness); page->activities = result.activities; const char *names[] = {"A", "B", "C"}; std::ostringstream text;
        text << "Felicidad máxima: " << result.maximumHappiness << "\nSecuencia: "; for (size_t i = 0; i < result.activities.size(); ++i) { if (i) text << " → "; text << names[result.activities[i]]; }
        setLabel(page->result, text.str()); gtk_widget_queue_draw(page->drawing);
    } catch (const std::exception &error) { ui::message(page->window, "No se puede resolver", error.what()); }
}

}

GtkWidget *createProgramacionDinamicaView(GtkWidget *window, GtkWidget *rootStack) {
    auto *page = new Page{}; page->window = window; page->rootStack = rootStack; page->internalStack = gtk_stack_new(); GtkWidget *root = ui::verticalBox(); gtk_container_set_border_width(GTK_CONTAINER(root), 14);
    GtkWidget *header = ui::grid(); gtk_grid_attach(GTK_GRID(header), ui::button("← Menú", G_CALLBACK(back), rootStack), 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(header), ui::label("Programación dinámica"), 1, 0, 1, 1); ui::add(root, header);
    GtkWidget *setup = ui::verticalBox(); ui::add(setup, ui::label("Pantalla 1 · indique los días manualmente o cargue una planificación pequeña.")); GtkWidget *setupGrid = ui::grid(); page->days = ui::entry("Ejemplo: 4"); ui::row(setupGrid, 0, "Cantidad de días:", page->days); page->example = gtk_combo_box_text_new(); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Manual"); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Ejemplo: 4 días"); gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(page->example), "Ejemplo: 6 días"); gtk_combo_box_set_active(GTK_COMBO_BOX(page->example), 0); ui::row(setupGrid, 1, "Caso prehecho:", page->example); ui::add(setup, setupGrid); ui::add(setup, ui::button("Crear planificación →", G_CALLBACK(configure), page)); gtk_stack_add_named(GTK_STACK(page->internalStack), setup, "setup");
    GtkWidget *workspace = ui::verticalBox(); ui::add(workspace, ui::label("Pantalla 2 · agregue un día con los valores de felicidad para A, B y C.")); GtkWidget *body = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12); GtkWidget *left = ui::verticalBox(); GtkWidget *right = ui::verticalBox();
    GtkWidget *values = ui::grid(); page->activityA = ui::entry("A"); page->activityB = ui::entry("B"); page->activityC = ui::entry("C"); gtk_grid_attach(GTK_GRID(values), page->activityA, 0, 0, 1, 1); gtk_grid_attach(GTK_GRID(values), page->activityB, 1, 0, 1, 1); gtk_grid_attach(GTK_GRID(values), page->activityC, 2, 0, 1, 1); gtk_grid_attach(GTK_GRID(values), ui::button("＋ Agregar día", G_CALLBACK(addDay), page), 3, 0, 1, 1); ui::add(left, values);
    page->progress = ui::label("Días agregados: 0"); ui::add(left, page->progress); page->entries = ui::list(); ui::add(left, ui::scrolled(page->entries, 180), TRUE); gtk_box_pack_start(GTK_BOX(body), left, TRUE, TRUE, 0);
    page->drawing = gtk_drawing_area_new(); gtk_widget_set_size_request(page->drawing, 450, 280); g_signal_connect(page->drawing, "draw", G_CALLBACK(draw), page); ui::add(right, ui::label("Secuencia óptima:")); ui::add(right, page->drawing, TRUE); GtkWidget *solveBox = ui::grid(); gtk_grid_attach(GTK_GRID(solveBox), ui::button("▶ Resolver felicidad máxima", G_CALLBACK(solve), page), 0, 0, 1, 1); ui::add(right, solveBox); page->result = ui::label("El resultado aparecerá aquí."); ui::add(right, page->result); gtk_box_pack_start(GTK_BOX(body), right, TRUE, TRUE, 0);
    ui::add(workspace, body, TRUE); gtk_stack_add_named(GTK_STACK(page->internalStack), workspace, "workspace"); ui::add(root, page->internalStack, TRUE); gtk_stack_set_visible_child_name(GTK_STACK(page->internalStack), "setup"); return root;
}
