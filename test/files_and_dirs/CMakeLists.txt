add_library(test_file_and_dirs
        test_files_and_dirs.cpp
)

target_include_directories(test_file_and_dirs
        PUBLIC ../../include
        PUBLIC ../test.hpp
)

target_link_libraries(test_file_and_dirs
        PRIVATE file_tree_core
        PRIVATE read_dir
        PRIVATE print_dir
)
