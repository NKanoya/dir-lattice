add_library(read_dir
        read_dir.cpp
        ../file_tree_core/files_and_dirs.cpp
        ../print_dir/print_dir.cpp
)

target_include_directories(read_dir
        PUBLIC ../../include
)