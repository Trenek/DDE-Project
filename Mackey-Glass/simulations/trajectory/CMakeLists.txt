project(Trajectory LANGUAGES CXX)

add_executable(Trajectory
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)
target_link_libraries(Trajectory Common)

setupGnuPlot(TrajectoryPlot "main.gnuplot"
    "traj.dat"
)
