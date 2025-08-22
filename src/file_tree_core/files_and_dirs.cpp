///
/// @name @c files_and_dirs.cpp
///
/// Implementations of the classes that are handles of the disk conceptions: files and directories.
/// @see Declaration in @c include/files_and_dirs.hpp
///

#include "../../include/files_and_dirs.hpp"

namespace DirLattice{

    // File::File(std::string&& name): name(std::move(name)) {}

    /*
     * Implementations of the methods of class Directory
     */

    Directory::Directory(size_t layer, std::string&& name)
        : layer(layer), name(std::move(name)) {}

    Directory::Directory(size_t layer,
                         std::string&& name,
                         std::vector<std::unique_ptr<Directory>>&& sub_dirs,
                         std::vector<File>&& file_list) : layer(layer), name(std::move(name)),
            sub_dirs(std::move(sub_dirs)), file_list(std::move(file_list)) {}

    Directory& Directory::addFile(File&& file) noexcept {
        // Directly return when the string is empty
        if(file.name.empty()){
            return *this;
        }
        // or move the string into the list
        file_list.emplace_back(std::move(file));
        // return itself for chaining calls
        return *this;
    }

    SubDirectory Directory::newSubdirectory(std::string&& new_dir_name) noexcept {
        // Create a new Directory object wrapped in a unique pointer
        // Use constructor instead of `std::make_unique` because the constructor of Directory is private
        std::unique_ptr<Directory> ptr(new Directory(layer + 1, std::move(new_dir_name)));
        // Add the pointer to the subdirectory list of the parent directory
        sub_dirs.emplace_back(std::move(ptr));
        // return the reference of the resource (not the raw pointer)
        return *(*(sub_dirs.end() - 1));
    }

    /*
     * Implementations of the methods of class RootDirectory
     */

    RootDirectory::RootDirectory(): Directory(0,""), m_is_valid(false) {}

    RootDirectory::RootDirectory(std::string&& name): m_is_valid(true), Directory(0, std::move(name)) {}

    RootDirectory::RootDirectory(RootDirectory&& other) noexcept
        // move all properties
        : m_is_valid(other.m_is_valid),
          Directory(0,
                    std::move(other.name),
                    std::move(other.sub_dirs),
                    std::move(other.file_list)) {
        // turn the origin object into invalid
        other.m_is_valid = false;
    }

    RootDirectory& RootDirectory::operator=(RootDirectory&& other) noexcept {
        // move all properties
        m_is_valid = other.m_is_valid;
        layer = other.layer;
        name = std::move(other.name);
        sub_dirs = std::move(other.sub_dirs);
        file_list = std::move(other.file_list);

        // turn the origin object into invalid
        other.m_is_valid = false;

        return *this;
    }
}
