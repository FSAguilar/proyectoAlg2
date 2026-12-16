#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

int main() {
    int days;
    std::cin >> days;
    std::vector<std::array<int, 3>> happiness(days);
    for (auto &day : happiness) std::cin >> day[0] >> day[1] >> day[2];

    std::vector<std::array<int, 3>> best(days), previous(days);
    best[0] = happiness[0];
    for (int day = 1; day < days; ++day) {
        for (int activity = 0; activity < 3; ++activity) {
            int previousActivity = activity == 0 ? 1 : 0;
            for (int candidate = 0; candidate < 3; ++candidate) {
                if (candidate != activity && best[day - 1][candidate] > best[day - 1][previousActivity])
                    previousActivity = candidate;
            }
            best[day][activity] = happiness[day][activity] + best[day - 1][previousActivity];
            previous[day][activity] = previousActivity;
        }
    }

    int last = std::max_element(best.back().begin(), best.back().end()) - best.back().begin();
    std::vector<int> plan(days);
    for (int day = days - 1; day >= 0; --day) {
        plan[day] = last;
        if (day) last = previous[day][last];
    }

    const char *names[] = {"A", "B", "C"};
    std::cout << "Felicidad maxima: " << best.back()[plan.back()] << "\nActividades: ";
    for (int day = 0; day < days; ++day) {
        if (day) std::cout << " -> ";
        std::cout << names[plan[day]];
    }
    std::cout << '\n';
}
