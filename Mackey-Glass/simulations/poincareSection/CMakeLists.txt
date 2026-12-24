project(PoincareSection LANGUAGES CXX)

add_executable(PoincareSection
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)
target_link_libraries(PoincareSection Common)

setupGnuPlot(PoincareSectionPlot "main.gnuplot"
    "poincareSection.dat"
)
setupGnuPlot(PoincareSectionWithTrajectoryPlot "withTrajectory.gnuplot"
    "poincareSectionForTrajectory.dat"
    "traj.dat"
)
