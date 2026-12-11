target_sources(${SORT_LIB} PRIVATE
    bubble_sort.cpp
)

target_include_directories(${SORT_LIB} PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)