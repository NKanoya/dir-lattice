///
/// @name @c read_dir.hpp
///
/// Declarations of the functions reading physic directory and generate @c Directory object
///
/// @fn @c readDirectory() reads physic directory and create a mapping @c RootDirectory object
/// @fn @c newRoot() (internally used) create an empty but valid root directory for the beginning of the recursion
/// @fn @c recursive_readDirectory() (internally used) literal indexes for the symbol list
///
/// @see implementations in @c src/read_dir/reaa_dir.cpp
///

#ifndef DIRLATTICE_READ_DIR_HPP
#define DIRLATTICE_READ_DIR_HPP

#include <filesystem>
#include "files_and_dirs.hpp"

namespace DirLattice {

    /**
     * @brief A global function for reading a directory in the physic memory, with complete subdirectories'
     * and possessing files' relationship, outputting a RootDirectory object.
     *
     * @param path(const string&) the path of the root directory
     * @return a complete RootDirectory object, with detailed subordinate subdirectories and files recorded
     */
    RootDirectory readDirectory(const std::string& path);

    /**
     * @brief An internal function to create an empty RootDirectory name
     *
     * Called before recursive reading directories, setting the commencement of the recursion,
     * with a new empty RootDirectory object
     *
     * The function will only record the name of the root directory, not including the directories'
     * belonging relationship. The latter will be recorded after recursive traversal
     * @see recursive_readDirectory()
     *
     * @param path(string) the path
     * @return an empty but valid RootDirectory object with the same name
     */
    static RootDirectory newRoot(const std::string& path);

    /**
     * @brief An internal function for recursive directory reading
     *
     * Reading the path and storing the subordinated files and subdirectories into a Directory object
     *
     * Special version for recursive call
     *
     * @param path(const string&) the path of the directory
     * @param current_dir(Directory*) the information of the path will be stored in this current
     */
    static void recursive_readDirectory(const std::string& path, Directory* current_dir);

}

#endif //DIRLATTICE_READ_DIR_HPP
