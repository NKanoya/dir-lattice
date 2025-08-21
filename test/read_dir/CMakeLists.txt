add_library(test_read_dir
        test_read_dir.cpp
)

target_include_directories(test_read_dir
        PUBLIC ../../include
        PUBLIC ../test.hpp
)

target_link_libraries(test_read_dir
        PRIVATE file_tree_core
        PRIVATE read_dir
        PRIVATE print_dir
)