///
/// @name @c read_dir.cpp
///
/// Implementations of the functions of reading physic directory and generate @c Directory object
/// relationship net.
/// @see Declaration in @c include/read_dir.hpp
///

#include "../../include/read_dir.hpp"
#include <iostream>

namespace DirLattice {

    namespace fs = std::filesystem;

    RootDirectory newRoot(const std::string& path) {
        if (!fs::exists(path) || !fs::is_directory(path)) {
            std::cerr << "Error: Path does not exist or is not a directory." << std::endl;
            return {};
        }

        return RootDirectory(fs::path(path).filename());
    }


    void recursive_readDirectory(const std::string& path, Directory* current_dir){
        for (const auto& entry : fs::directory_iterator(path)) {
            if(entry.is_directory()){
                std::string name = fs::path(entry.path()).filename(), name_copy = name;
                SubDirectory sub_dir = current_dir -> newSubdirectory(std::move(name_copy));
                recursive_readDirectory(entry.path(),&sub_dir);
            } else {
                std::string name = fs::path(entry.path()).filename();
                current_dir -> addFile(std::move(name));
            }
        }
    }

    RootDirectory readDirectory(const std::string & path){
        std::string path_copy = path;
        RootDirectory root = newRoot(std::move(path_copy));
        recursive_readDirectory(path, &root);
        return root;
    }

}