#include <capd/capdlib.h>

#include "mackeyGlass.hpp"
#include "draw.hpp"

#include "methods.hpp"

#define N 5

constexpr double side = 10e-6;
constexpr double n = 9.65;
constexpr uint32_t order = 20;

int main() {
    class gnuPlotManager manager{{
        "poincareSection.dat",
        "poincareSectionForTrajectory.dat",
    }};

    capd::LDMap f{mackeyGlass<N>, N + 1, N + 1, 1}; {
        f.setParameter(0, n);
    }
    capd::LDOdeSolver solver{f, order};
    capd::LDCoordinateSection section{N + 1, 0, 0.82};

    capd::LDPoincareMap map{solver, section, capd::poincare::MinusPlus};

    const capd::LDVector u{0.6,0.5618695104336075,0.6204585444319234,0.7708628763257664,0.94131646849228,1.020675789800567};

    const capd::LDVector fixed = Newton(map(u), map, N);
    const capd::LDMatrix Re = basisForSection(fixed, map, f, N);
    const capd::LDMatrix Rem = capd::matrixAlgorithms::gaussInverseMatrix(Re);
    capd::LDVector curr = fixed;

    while (true) {
        const capd::LDVector cut = Rem * (curr - fixed);

        manager.print(0, "{} {}\n", cut[1], cut[2]);
        manager.print(1, "{} {}\n", curr[0], curr[N]);

        curr = map(curr);
    }
    manager.fflush();

    return 0;
}
