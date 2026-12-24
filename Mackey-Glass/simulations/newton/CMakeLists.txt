project(Newton LANGUAGES CXX)

add_executable(Newton
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)
target_link_libraries(Newton Common)

setupGnuPlot(NewtonPlot "main.gnuplot"
    "periodic.dat"
)
setupGnuPlot(NewtonOverTrajectoryPlot "withTrajectory.gnuplot"
    "periodic.dat"
    "traj.dat"
)
