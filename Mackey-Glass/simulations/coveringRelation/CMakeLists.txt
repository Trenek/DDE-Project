project(CoveringRelation LANGUAGES CXX)

add_executable(CoveringRelation
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)
target_link_libraries(CoveringRelation Common)

setupGnuPlot(CoveringRelationPlot "main.gnuplot"
    "cRel.dat"
)
