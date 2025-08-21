add_library(command
        command.cpp
)

target_include_directories(command
        PUBLIC ../../include
)

target_link_libraries(command
        PRIVATE file_tree_core
        PRIVATE read_dir
        PRIVATE print_dir
)