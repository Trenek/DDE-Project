#include <capd/capdlib.h>

#include "mackeyGlass.hpp"
#include "draw.hpp"

#include "methods.hpp"

#define N 5

static capd::LDMatrix calcEigenVector(capd::LDVector u0, capd::LDPoincareMap map) {
    capd::LDMatrix dPhi(N + 1, N + 1);

    capd::LDVector u1 = map(u0, dPhi);
    capd::LDMatrix dP = map.computeDP(u0, dPhi);

    capd::LDVector eigRe(N + 1);
    capd::LDVector eigIm(N + 1);
    capd::LDMatrix vectRe(N + 1, N + 1);
    capd::LDMatrix vectIm(N + 1, N + 1);

    capd::alglib::computeEigenvaluesAndEigenvectors(dP, eigRe, eigIm, vectRe, vectIm);

    return capd::matrixAlgorithms::gaussInverseMatrix(vectRe) * dP * vectRe;
}

static void drawBorder(double b0, double b1, double e0, double e1, capd::LDMatrix A, struct gnuPlotManager *manager) {
    capd::LDVector v(N + 1);
    capd::LDVector img;

    for (double t = 0; t <= 1.0; t += 0.05) {
        v[0] = b0 + t * (e0 - b0);
        v[1] = b1 + t * (e1 - b1);
        
        img = A * v;
        manager->print(0, "{} {}\n", img[0], img[1]);
    }
};

static void drawInitialRectangle(double side, struct gnuPlotManager *manager) {
    manager->print(0, "{} {}\n", -side, -side);
    manager->print(0, "{} {}\n", side, -side);
    manager->print(0, "{} {}\n", side, side);
    manager->print(0, "{} {}\n", -side, side);
    manager->print(0, "{} {}\n", -side, -side);

    manager->print(0, "\n\n"); 
}

static void checkForCoveringRelationship(capd::LDVector u, capd::LDPoincareMap map, struct gnuPlotManager *manager, double side) {
    capd::LDVector l(N + 1); {
        l[0] = -side; 
    }
    capd::LDVector r(N + 1); {
        r[0] = side;
    }

    capd::LDMatrix A = calcEigenVector(Newton(u, map, N), map);

    drawBorder(-side, -side, side, -side, A, manager);
    drawBorder(side, -side, side, side, A, manager);
    drawBorder(side, side, -side, side, A, manager);
    drawBorder(-side, side, -side, -side, A, manager);
}

int main() {
    class gnuPlotManager manager{{
        {
            .file = "cRel.dat",
        },
    }};

    constexpr double n = 8.7;
    constexpr uint32_t order = 20;
    capd::LDMap f{mackeyGlass<N>, N + 1, N + 1, 1};
    capd::LDOdeSolver solver{f, order}; {
        solver.setStep(0.01);
    }
    capd::LDCoordinateSection section{N + 1, 0, 0.6};
    capd::LDPoincareMap map{solver, section, capd::poincare::MinusPlus};

    double side = 10e-20;
    capd::LDVector u(N + 1); {
        for (auto &e : u) {
            e = 1.1; 
        }
        u[0] = 0.6; 
    }

    drawInitialRectangle(side, &manager);

    // for (double n = 8.7; n < 9; n += 0.001) {
        f.setParameter(0, n);
        checkForCoveringRelationship(u, map, &manager, side);

        manager.fflush();
    // }

    return 0;
}
// drugi Puancare
// Puancare map (set, Macierz, punkt (wektor))
// C0Rect2Set <<<<<------------ lepsze
// C1Rect2Set(x0, macierz współrzędnych, promień) <------- przekomplikowane
// Tripleton??
//
// Interwały
