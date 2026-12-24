project(IntervalCoveringRelation LANGUAGES CXX)

add_executable(IntervalCoveringRelation
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)
target_link_libraries(IntervalCoveringRelation Common)

setupGnuPlot(IntervalCoveringRelationPlot "main.gnuplot"
    "iCoverRel.dat"
)
