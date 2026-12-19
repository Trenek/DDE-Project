#include <capd/capdlib.h>

#include <iomanip>
#include <print>

capd::LDVector Newton(capd::LDVector u, capd::LDPoincareMap map, const int N) {
    capd::vectalg::MaxNorm<capd::LDVector, capd::LDMatrix> maxNorm;

    capd::LDMatrix Dphi(N + 1, N + 1);
    Dphi = capd::LDMatrix::Identity(N + 1);
    capd::LDVector P = map(u, Dphi);

    size_t i = 0;

    while (maxNorm(P - u) >= 1e-18) {
        std::print("Iteracja {}: Blad {}\n", i++, maxNorm(P - u));

        u -= capd::matrixAlgorithms::gaussInverseMatrix(
            map.computeDP(P, Dphi) - capd::LDMatrix::Identity(N + 1)
        ) * (P - u);
        COUT(u)
        Dphi = capd::LDMatrix::Identity(N + 1);
        P = map(u, Dphi);
    }

    std::cout.precision(17);
    COUT(u);

    return u;
}
