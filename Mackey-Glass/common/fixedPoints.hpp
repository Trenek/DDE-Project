#include "mackeyGlass.hpp"
#include "methods.hpp"

template<size_t N>
capd::LDVector getFixedPoint897() {
    constexpr uint32_t order = 20;
    constexpr double n = 8.97;

    capd::LDMap f{mackeyGlass<N>, N + 1, N + 1, 1}; {
        f.setParameter(0, n);
    }

    capd::LDVector u(N + 1); {
        u = 1.1;
        u[0] = 0.6; 
    }

    capd::LDOdeSolver::StepControlType s{2, 1.0 / 0x4000000};
    capd::LDOdeSolver solver{f, order, s};

    capd::LDCoordinateSection section{N + 1, 0, 0.6};
    capd::LDPoincareMap map{solver, section, capd::poincare::MinusPlus};

    return Newton(u, map, N);
}

template<size_t N>
capd::LDVector getFixedPoint750() {
    constexpr uint32_t order = 20;
    constexpr double n = 7.80;

    capd::LDMap f{mackeyGlass<N>, N + 1, N + 1, 1}; {
        f.setParameter(0, n);
    }

    capd::LDVector u(N + 1); {
        u = 1.1;
        u[0] = 0.6; 
    }

    capd::LDOdeSolver::StepControlType s{2, 1.0 / 0x4000000};
    capd::LDOdeSolver solver{f, order, s};

    capd::LDCoordinateSection section{N + 1, 0, 0.6};
    capd::LDPoincareMap map{solver, section, capd::poincare::MinusPlus};

    return Newton(u, map, N);
}
