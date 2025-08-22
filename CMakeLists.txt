cmake_minimum_required(VERSION 3.29)
project(DirLattice)

set(CMAKE_CXX_STANDARD 17)

# source module directory
add_subdirectory(src/file_tree_core)
add_subdirectory(src/read_dir)
add_subdirectory(src/print_dir)
add_subdirectory(src/command)

# test directory
add_subdirectory(test/read_dir)
add_subdirectory(test/files_and_dirs)

add_executable(d-lat
        src/main.cpp
)

# related libraries
target_link_libraries(d-lat
        # necessary module
        PRIVATE file_tree_core
        PRIVATE read_dir
        PRIVATE print_dir
        PRIVATE command

        # test instance
        # PRIVATE test_file_and_dirs
        # PRIVATE test_read_dir
)