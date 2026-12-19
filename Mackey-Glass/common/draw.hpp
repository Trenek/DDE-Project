#include <print>
#include <vector>

struct thing {
    FILE *dataFile;
    const char *file;
};

class gnuPlotManager {
public:
    std::vector<struct thing> drawers;

    gnuPlotManager(std::vector<struct thing> &&array);
    ~gnuPlotManager();

    template <typename... Args>
    void print(size_t i, std::format_string<Args...> s, Args&&... args) {
        std::print(this->drawers[i].dataFile, s, std::forward<Args>(args)...);
    }

    void fflush();
};
