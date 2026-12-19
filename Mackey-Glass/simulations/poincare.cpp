#include <capd/capdlib.h>

#include "mackeyGlass.hpp"
#include "draw.hpp"

#include "methods.hpp"

#define N 5

constexpr double side = 10e-6;
constexpr double n = 9.65;
constexpr uint32_t order = 20;

static size_t getMostStable(capd::LDVector vec) {
    size_t result = 0;

    for (size_t i = 1; i < vec.dimension(); i += 1) {
        if (std::abs(vec[i]) < std::abs(vec[result])) {
            result = i;
        }
    }

    return result;
}

static size_t getMostUnstable(capd::LDVector vec) {
    size_t result = 0;

    for (size_t i = 1; i < vec.dimension(); i += 1) {
        if (std::abs(vec[i]) > std::abs(vec[result])) {
            result = i;
        }
    }

    return result;
}

long double mostUnstableValue(capd::LDVector u0, capd::LDPoincareMap map, capd::LDMap f) {
    capd::LDMatrix result(N + 1, N + 1);

    capd::LDMatrix dPhi(N + 1, N + 1);

    capd::LDVector u1 = map(u0, dPhi);
    capd::LDMatrix dP = map.computeDP(u0, dPhi);

    capd::LDVector eigRe(N + 1);
    capd::LDVector eigIm(N + 1);
    capd::LDMatrix vectRe(N + 1, N + 1);
    capd::LDMatrix vectIm(N + 1, N + 1);

    capd::alglib::computeEigenvaluesAndEigenvectors(dP, eigRe, eigIm, vectRe, vectIm);

    size_t mostStable = getMostStable(eigRe);
    size_t mostUnstable = getMostUnstable(eigRe);

    return eigRe[mostUnstable];
}

int main() {
    class gnuPlotManager manager{{
        "poincare.dat",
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
    capd::LDVector vu = Re.column(1);
    if (vu.normalize()) {
        capd::LDVector curr = fixed + 0.50 * vu;
        capd::LDVector y0 = Rem * (curr - fixed);

        COUT(y0);

        // manager.print(0, "{} {}\n", curr[0], curr[N]);
        manager.print(0, "{} {}\n", y0[1], y0[2]);
        manager.fflush();

        while (true) {
            curr = map(curr);
            COUT(curr);
            capd::LDVector y = Rem * (curr - fixed);

            COUT(y);

            // manager.print(0, "{} {}\n", curr[0], curr[N]);
            manager.print(0, "{} {}\n", y[1], y[2]);
            manager.fflush();

            y0 = y;
        }
    }

    return 0;
}
