#include <capd/capdlib.h>

#include "mackeyGlass.hpp"
#include "draw.hpp"

#include "methods.hpp"

#define N 5

constexpr double side = 10e-6;
constexpr double n = 8.97;
constexpr uint32_t order = 20;

static void drawInitialRectangle(capd::IVector v, struct gnuPlotManager *manager) {
    manager->print(0, "{} {}\n", v[1].leftBound(), v[2].leftBound());
    manager->print(0, "{} {}\n", v[1].rightBound(), v[2].leftBound());
    manager->print(0, "{} {}\n", v[1].rightBound(), v[2].rightBound());
    manager->print(0, "{} {}\n", v[1].leftBound(), v[2].rightBound());
    manager->print(0, "{} {}\n", v[1].leftBound(), v[2].leftBound());

    manager->print(0, "\n\n"); 
}

static bool mainCheck(capd::IVector x, capd::IVector fx) {
    bool result = true;

    for (size_t i = 2; result && i < x.dimension(); i += 1) {
        result = x[i].containsInInterior(fx[i]);
    }

    return result;
}

static bool sideCheck(capd::IVector x, capd::IVector fxl, capd::IVector fxr) {
    bool result = fxl[1] < x[1] && fxr[1] > x[1] || fxr[1] < x[1] && fxl[1] > x[1];

    for (size_t i = 2; result && i < x.dimension(); i += 1) {
        result = x[i].containsInInterior(fxl[i]) && x[i].containsInInterior(fxr[i]);
    }

    return result;
}

static bool checkCoveringRelation(capd::IVector iFixed, capd::IMatrix iRe) {
    capd::IMap iF{mackeyGlass<N>, N + 1, N + 1, 1}; {
        iF.setParameter(0, n);
    }
    capd::IOdeSolver iSolver{iF, order};
    capd::ICoordinateSection iSection{N + 1, 0, 0.6};
    capd::IPoincareMap iMap{iSolver, iSection, capd::poincare::MinusPlus};

    capd::IMatrix iRem = capd::matrixAlgorithms::gaussInverseMatrix(iRe);

    capd::IVector iFixedL{iFixed}; iFixedL -= (capd::IVector)iRe.column(1) * side;
    capd::IVector iFixedR{iFixed}; iFixedR += (capd::IVector)iRe.column(1) * side;

    capd::IVector r(N + 1); {
        for (size_t i = 1; i < N + 1; i += 1) {
            r[i] = capd::Interval(-side, side);
        }
    }
    capd::IVector rL{r}; rL[1] = capd::Interval(-10e-10, 10e-10);
    capd::IVector rR{r}; rR[1] = capd::Interval(-10e-10, 10e-10);

    capd::C0Rect2Set x{iFixed, iRe, r};
    capd::C0Rect2Set xL{iFixedL, iRe, rL};
    capd::C0Rect2Set xR{iFixedR, iRe, rR};

    capd::DInterval tt;
    capd::IVector fX = iMap(x, iFixed, iRem, tt);
    capd::IVector fXL = iMap(xL, iFixed, iRem, tt);
    capd::IVector fXR = iMap(xR, iFixed, iRem, tt);

    return mainCheck(r, fX) && sideCheck(r, fXL, fXR);
}

static void drawCoveringRelation(capd::IVector iFixed, capd::IMatrix iRe, struct gnuPlotManager *manager) {
    capd::IMap iF{mackeyGlass<N>, N + 1, N + 1, 1}; {
        iF.setParameter(0, n);
    }
    capd::IOdeSolver iSolver{iF, order};
    capd::ICoordinateSection iSection{N + 1, 0, 0.6};
    capd::IPoincareMap iMap{iSolver, iSection, capd::poincare::MinusPlus};

    capd::IMatrix iRem = capd::matrixAlgorithms::gaussInverseMatrix(iRe);

    capd::IVector iFixedL{iFixed}; iFixedL -= (capd::IVector)iRe.column(1) * side;
    capd::IVector iFixedR{iFixed}; iFixedR += (capd::IVector)iRe.column(1) * side;

    capd::IVector r(N + 1); {
        for (size_t i = 1; i < N + 1; i += 1) {
            r[i] = capd::Interval(-side, side);
        }
    }
    capd::IVector rL{r}; rL[1] = capd::Interval(-10e-10, 10e-10);
    capd::IVector rR{r}; rR[1] = capd::Interval(-10e-10, 10e-10);

    capd::C0Rect2Set x{iFixed, iRe, r};
    capd::C0Rect2Set xL{iFixedL, iRe, rL};
    capd::C0Rect2Set xR{iFixedR, iRe, rR};
    capd::DInterval tt;

    capd::IVector rX = x.affineTransformation(iRem, iFixed);
    capd::IVector rXL = xL.affineTransformation(iRem, iFixed);
    capd::IVector rXR = xR.affineTransformation(iRem, iFixed);
    capd::IVector fX = iMap(x, iFixed, iRem, tt);
    capd::IVector fXL = iMap(xL, iFixed, iRem, tt);
    capd::IVector fXR = iMap(xR, iFixed, iRem, tt);

    drawInitialRectangle(rX, manager);
    drawInitialRectangle(rXL, manager);
    drawInitialRectangle(rXR, manager);
    drawInitialRectangle(fX, manager);
    drawInitialRectangle(fXL, manager);
    drawInitialRectangle(fXR, manager);
}

int main() {
    class gnuPlotManager manager{{
        {
            .file = "iCoverRel.dat",
        },
    }};

    capd::LDMap f{mackeyGlass<N>, N + 1, N + 1, 1};
    capd::LDOdeSolver solver{f, order}; {
        solver.setStep(0.01);
    }
    capd::LDCoordinateSection section{N + 1, 0, 0.6};
    capd::LDPoincareMap map{solver, section, capd::poincare::MinusPlus};

    capd::LDVector u(N + 1); {
        for (auto &e : u) {
            e = 1.1; 
        }
        u[0] = 0.6; 
    }

    f.setParameter(0, n);

    capd::LDVector fixed = Newton(u, map, N);
    capd::IVector iFixed{fixed};
    capd::LDMatrix Re = basisForSection(fixed, map, f, N);

    drawCoveringRelation(iFixed, Re, &manager);
    std::print("{}\n", checkCoveringRelation(iFixed, Re));

    manager.fflush();

    return 0;
}
