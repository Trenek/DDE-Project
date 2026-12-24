project(Bifurcation LANGUAGES CXX)

add_executable(Bifurcation
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)
target_link_libraries(Bifurcation Common)

setupGnuPlot(BifurcationPlot "main.gnuplot"
    "bif.dat"
)
