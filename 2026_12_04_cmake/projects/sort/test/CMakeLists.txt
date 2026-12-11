add_executable(test_bubble test_bubble.cpp)

target_link_libraries(test_bubble PRIVATE
    gtest
    ${SORT_LIB}
)

add_test(NAME test_bubble COMMAND test_bubble)
