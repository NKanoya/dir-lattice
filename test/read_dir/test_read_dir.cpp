//
// TODO: Implement the file reading logic here.
//

#include "../../include/files_and_dirs.hpp"
#include <iostream>
#include "../../include/read_dir.hpp"

namespace _test_file_tree_print {

    extern const char * _test_path;

    void test_read_dir(){

        auto root = DirLattice::readDirectory(_test_path);

        if(root.is_valid()){
            root.print();
        }

    }

}
