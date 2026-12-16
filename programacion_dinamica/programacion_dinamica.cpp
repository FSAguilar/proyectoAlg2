#include "programacion_dinamica.h"

#include <algorithm>
#include <stdexcept>

namespace programacion_dinamica {

Result solve(const std::vector<std::array<int, 3>> &happiness) {
    if (happiness.empty()) throw std::invalid_argument("Debe existir al menos un día.");
    const int days = static_cast<int>(happiness.size());
    std::vector<std::array<int, 3>> best(days), previous(days);
    best[0] = happiness[0];
    for (int day = 1; day < days; ++day) {
        for (int activity = 0; activity < 3; ++activity) {
            int previousActivity = activity == 0 ? 1 : 0;
            for (int candidate = 0; candidate < 3; ++candidate)
                if (candidate != activity && best[day - 1][candidate] > best[day - 1][previousActivity]) previousActivity = candidate;
            best[day][activity] = happiness[day][activity] + best[day - 1][previousActivity];
            previous[day][activity] = previousActivity;
        }
    }
    int last = std::max_element(best.back().begin(), best.back().end()) - best.back().begin();
    std::vector<int> activities(days);
    for (int day = days - 1; day >= 0; --day) { activities[day] = last; if (day) last = previous[day][last]; }
    return {best.back()[activities.back()], activities};
}

}
