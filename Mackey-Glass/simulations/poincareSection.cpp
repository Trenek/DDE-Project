#include <capd/capdlib.h>

#include "mackeyGlass.hpp"
#include "draw.hpp"

#include "methods.hpp"

#define N 5

constexpr double side = 10e-6;
constexpr double n = 9.65;
constexpr uint32_t order = 20;

void print(class gnuPlotManager &manager, capd::LDVector &&v) {
    manager.print(0, "{} {}\n", v[1], v[2]);
}

void print(class gnuPlotManager &manager, capd::LDVector &v) {
    manager.print(0, "{} {}\n", v[1], v[2]);
}

int main() {
    class gnuPlotManager manager{{
        "poincareSection.dat",
    }};

    capd::LDMap f{mackeyGlass<N>, N + 1, N + 1, 1}; {
        f.setParameter(0, n);
    }
    capd::LDOdeSolver solver{f, order}; {
        solver.setStep(0.01);
    }
    capd::LDCoordinateSection section{N + 1, 0, 0.82};
    capd::LDPoincareMap map{solver, section, capd::poincare::MinusPlus};

    capd::LDVector u{0.6,0.5618695104336075,0.6204585444319234,0.7708628763257664,0.94131646849228,1.020675789800567};

    u = map(u);

    capd::LDVector fixed = Newton(u, map, N);
    capd::LDMatrix Re = basisForSection(fixed, map, f, N);
    capd::LDMatrix Rem = capd::matrixAlgorithms::gaussInverseMatrix(Re);
    capd::LDVector vu = Re.column(1); {
        vu.normalize();
    }
    capd::LDVector curr = fixed + 0.5 * vu;

    // print(manager, curr);
    print(manager, Rem * (curr - fixed));
    manager.fflush();

    while (true) {
        curr = map(curr);

        // print(manager, curr);
        print(manager, Rem * (curr - fixed));
    }
    manager.fflush();

    return 0;
}
