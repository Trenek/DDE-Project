#include <unistd.h>

#include "draw.hpp"

void gnuPlotManager::fflush() {
    for (const auto &drawer : this->drawers) {
        std::fflush(drawer.dataFile);
    }
}

gnuPlotManager::gnuPlotManager(std::vector<struct thing> &&array) : drawers(std::move(array)) {
    for (auto &drawer : this->drawers) {
        drawer.dataFile = fopen(drawer.file, "w");
    }
}

gnuPlotManager::~gnuPlotManager() {
    for (auto &drawer : this->drawers) {
        fclose(drawer.dataFile);
    }
}
