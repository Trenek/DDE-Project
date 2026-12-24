function(setupGnuPlot TARGET_NAME SRC_FILE)
    foreach(data IN LISTS ARGN)
        list(APPEND DATA_FILES "${CMAKE_BINARY_DIR}/${data}")
    endforeach()

    add_custom_target(${TARGET_NAME}
        COMMAND ${GNUPLOT_EXECUTABLE} -c
            "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_FILE}"
            ${DATA_FILES}
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_FILE}"
    )
endfunction()

add_subdirectory(trajectory)
add_subdirectory(bifurcation)
add_subdirectory(newton)
add_subdirectory(coveringRelation)
add_subdirectory(intervalCoveringRelation)
add_subdirectory(poincareSection)
