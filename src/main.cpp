
#include <map>
#include <iostream>

// For
#include "../include/files_and_dirs.hpp"

// For the declaration of test functions
#include "../test/test.hpp"

// Omit the namespace of test functions
using namespace _test_file_tree_print;



int main(int argc, char* argv[]) {

    _test_file_tree_print::test_files_and_dirs();

    _test_file_tree_print::test_read_dir();
    return 0;
}