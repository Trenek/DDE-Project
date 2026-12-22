macro(setupGnuPlot TARGET_NAME SRC_FILE DATA_FILE)
    add_custom_target(${TARGET_NAME}
        COMMAND ${GNUPLOT_EXECUTABLE} -c "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_FILE}" "${CMAKE_BINARY_DIR}/${DATA_FILE}"
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_FILE}"
    )
endmacro()

macro(setupGnuPlot2 TARGET_NAME SRC_FILE DATA_FILE DATA_FILE2)
    add_custom_target(${TARGET_NAME}
        COMMAND ${GNUPLOT_EXECUTABLE} -c "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_FILE}" "${CMAKE_BINARY_DIR}/${DATA_FILE}" "${CMAKE_BINARY_DIR}/${DATA_FILE2}"
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_FILE}"
    )
endmacro()

project(Trajectory LANGUAGES CXX)
add_executable(Trajectory
    "${CMAKE_CURRENT_SOURCE_DIR}/trajectory.cpp"
)
target_link_libraries(Trajectory Common)
setupGnuPlot(TrajectoryPlot "trajectory.gnuplot" "traj.dat")

project(Bifurcation LANGUAGES CXX)
add_executable(Bifurcation
    "${CMAKE_CURRENT_SOURCE_DIR}/bifurcation.cpp"
)
target_link_libraries(Bifurcation Common)
setupGnuPlot(BifurcationPlot "bifurcation.gnuplot" "bif.dat")

project(Newton LANGUAGES CXX)
add_executable(Newton
    "${CMAKE_CURRENT_SOURCE_DIR}/newton.cpp"
)
target_link_libraries(Newton Common)
setupGnuPlot(NewtonPlot "newton.gnuplot" "periodic.dat")
setupGnuPlot2(NewtonOverTrajectoryPlot "newtonOverTrajectory.gnuplot" "periodic.dat" "traj.dat")

project(CoveringRelation LANGUAGES CXX)
add_executable(CoveringRelation
    "${CMAKE_CURRENT_SOURCE_DIR}/coveringRelation.cpp"
)
target_link_libraries(CoveringRelation Common)
setupGnuPlot(CoveringRelationPlot "coveringRelation.gnuplot" "cRel.dat")

project(IntervalCoveringRelation LANGUAGES CXX)
add_executable(IntervalCoveringRelation
    "${CMAKE_CURRENT_SOURCE_DIR}/intervalCoveringRelation.cpp"
)
target_link_libraries(IntervalCoveringRelation Common)
setupGnuPlot(IntervalCoveringRelationPlot "intervalCoveringRelation.gnuplot" "iCoverRel.dat")

project(PoincareSection LANGUAGES CXX)
add_executable(PoincareSection
    "${CMAKE_CURRENT_SOURCE_DIR}/poincareSection.cpp"
)
target_link_libraries(PoincareSection Common)
setupGnuPlot(PoincareSectionPlot "poincareSection.gnuplot" "poincareSection.dat")
setupGnuPlot2(PoincareSectionWithTrajectoryPlot "poincareSectionWithTrajectory.gnuplot" "poincareSectionForTrajectory.dat" "traj.dat")
