#include <capd/capdlib.h>

#include "mackeyGlass.hpp"
#include "draw.hpp"

#include "methods.hpp"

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

capd::LDMatrix basisForSection(capd::LDVector u0, capd::LDPoincareMap map, capd::LDMap f, const int N) {
    capd::LDMatrix result(N + 1, N + 1);

    capd::LDMatrix dPhi(N + 1, N + 1);

    capd::LDVector u1 = map(u0, dPhi);
    capd::LDMatrix dP = map.computeDP(u0, dPhi);

    capd::LDVector eigRe(N + 1);
    capd::LDVector eigIm(N + 1);
    capd::LDMatrix vectRe(N + 1, N + 1);
    capd::LDMatrix vectIm(N + 1, N + 1);

    capd::alglib::computeEigenvaluesAndEigenvectors(dP, eigRe, eigIm, vectRe, vectIm);

    COUT(vectRe);
    COUT(eigRe);

    size_t mostStable = getMostStable(eigRe);
    size_t mostUnstable = getMostUnstable(eigRe);

    result.column(0) = f(u0);
    result.column(1) = vectRe.column(mostUnstable);

    for (size_t srcCol = 0, targetCol = 2; srcCol <= N; srcCol += 1) {
        if (srcCol != mostStable && srcCol != mostUnstable) {
            result.column(targetCol) = vectRe.column(srcCol);

            targetCol++;
        }
    }

    return result;
}
