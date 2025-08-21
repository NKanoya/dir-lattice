//
// TODO: Implement the file reading logic here.
//

#include "../../include/files_and_dirs.hpp"
#include "iostream"

namespace _test_file_tree_print {

    void test_files_and_dirs(){

        // Create a root directory
        DirLattice::RootDirectory root("root");

        // Create new subdirectories in root
        // The type of directory in main() can only be lvalue-reference
        // You should use:
        // `SubDirectory` (using as `Directory&`) or `auto&` as type in definition,
        // owing to the fact that `Directory`'s copy constructor has been explicitly deleted
        DirLattice::SubDirectory dir1 = root.newSubdirectory("Dir1");
        DirLattice::SubDirectory dir2 = root.newSubdirectory("Dir2");

        // Create File objects
        DirLattice::File file1("File1.txt");
        DirLattice::File file2("File2.txt");

        // Add the Files objects in /root (in File object type)
        root.addFile(std::move(file1))
                .addFile(std::move(file2));

        // Add Files in /Dir1, /Dir2 (in string type)
        dir1.addFile("File1-1.txt");
        dir2.addFile("File2-1.txt");
        dir2.addFile("File2-2.txt");

        root.print();
    }

}

