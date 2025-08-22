///
/// @test @c test_files_and_dirs.cpp
///
/// Test processes on module @c read_dir .\n
///
/// Parse a disk directory into a @c Directory object, and print its directory relationship tree.
///

#include "../../include/files_and_dirs.hpp"
#include "../../include/read_dir.hpp"

// namespace for tests
namespace test_file_tree_print_ {

    // the path which is defined in test.hpp
    extern const char * test_path_;

    void test_read_dir(){

        // read a disk directory, and map its relationship net into the object 'root'
        auto root = DirLattice::readDirectory(test_path_);

        // validity check
        if(root.is_valid()){
            root.print();     // print the directory tree
        }

    }

}
