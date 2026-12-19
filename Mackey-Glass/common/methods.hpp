#include <capd/capdlib.h>

capd::LDVector Newton(capd::LDVector u, capd::LDPoincareMap map, const int N);
capd::LDMatrix basisForSection(capd::LDVector u0, capd::LDPoincareMap map, capd::LDMap f, const int N);
