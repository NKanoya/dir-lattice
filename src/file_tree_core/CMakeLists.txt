add_library(file_tree_core
        files_and_dirs.cpp
)

target_include_directories(file_tree_core
        PUBLIC ../../include
)