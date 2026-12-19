#include <capd/capdlib.h>

#include "mackeyGlass.hpp"
#include "draw.hpp"

#define N 5
#define n 9.65

int main() {
    class gnuPlotManager manager{{
        {
            .file = "traj.dat",
        }
    }};

    constexpr uint32_t order = 20;
    capd::LDMap f{mackeyGlass<N>, N + 1, N + 1, 1}; {
        f.setParameter(0, n);
    }
    capd::LDOdeSolver::StepControlType s{2, 1.0 / 0x4000000};
    capd::LDOdeSolver solver{f, order, s};

    capd::LDVector u{0.6,0.5618695104336075,0.6204585444319234,0.7708628763257664,0.94131646849228,1.020675789800567};

    long double t = 0.0;

    manager.print(0, "{} {}\n", u[0], u[N]);
    manager.fflush();

    while (true) {
        u = solver(t, u);
        manager.print(0, "{} {}\n", u[0], u[N]);
    }

    return 0;
}
