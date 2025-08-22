///
/// @name @c print_dir.hpp
///
/// Declarations of the handles of the disk conceptions: files and directories.
///
/// @class @c File representing a physic file
/// @class @c Directory representing a physic directory, contain files and pointers of subdirectories
/// @class @c RootDirectory ( Derived of @c Directory ) directory that does not belongs to any upper
/// directory (more independent)
/// @typedef @c SubDirectory ( @c Directory& ) a handle of directory objects whose copy constructors
/// are deleted
///
/// @see implementations in @c src/file_tree_core/file_tree_core.cpp
///

#ifndef DIRLATTICE_FILES_AND_DIRS_HPP
#define DIRLATTICE_FILES_AND_DIRS_HPP

#include <string>
#include <vector>
#include <memory>

namespace DirLattice{

    /**
     * @struct File
     *
     * @brief representing a file (directory not included) in the computer system
     *
     * The File class is currently only recording the name property, and serves only the interface
     * of name. The class can be expanded if necessary.
     */
    struct File {
        std::string name;   //

        /**
         * @brief the constructor of the struct, only a parameter of name needed
         *
         * @param name(const std::string& or const char*) controlling the file name
         */
        File(const std::string& name): name(name) {}
        File(const char * name): name(name) {}
    };

    /**
     * @typedef SubDirectory
     * @brief Defined as the reference of class Directory
     * @see class Directory
     *
     * The instances of Directory, served as subdirectories, are stored in standard containers in unique
     * pointer form, which made them difficult either to be copied(copy constructor is deleted) or conduct
     * moving semantics.
     *
     * The alias of the reference of Directory is to solve the problem, to access the directory objects
     * without copies or destruction of the container structure.
     *
     * @note Whereas the developer should carefully avoid hanging reference and pay attention to their lifecycle
     */
    class Directory; // Forward declaration of class Directory
    using SubDirectory = Directory&;

    /**
     * @class Directory
     *
     * @brief Representing a directory in the computer system
     * @see Derived class: RootDirectory
     * @see Alias: SubDirectory (using for Directory&)
     */
    class Directory {
    protected:
        size_t layer;         // Layer of the directory, the root's is 0
        std::string name;     // Name of the directory

        std::vector<std::unique_ptr<Directory>> sub_dirs; // Vector of the unique pointers of subdirectories
        std::vector<File> file_list;                      // Vector of the files in current directory

    protected:
        /**
         * @note the constructor directory is protected
         *
         * A @c Directory object can only be created by method @c newSubdirectory(), the methods will create a new
         * directory object in its subdirectories list
         *
         * The design is to to ensure the subordinate relationship of every subdirectory is maintained in any
         * time. Every @c Directory object (@c RootDirectory not included) should be put in a right vector of @c sub_dirs
         * of others since its construction.
         *
         * However a @c RootDirectory (Derived class of @c Directory) can be constructed randomly owing to its independence
         *
         * @brief the simple constructor of class Directory
         * @param layer( @c size_t ) the layer of the directory. the root's is  @c 0
         * @param name( @c std::string&& ) the name of the directory
         */
        Directory(size_t layer, std::string&& name);
        /**
         * @brief the complete constructor of class @c Directory
         *
         * This version of constructor is currently not used
         *
         * @param layer( @c size_t ) the layer of the directory. the root's is 0
         * @param name( @c std::string&& ) the name of the directory
         * @param sub_dirs( @c std::vector&lt;std::unique_ptr&lt;Directory&gt;&gt;&& ) the vector of subdirectories
         * @param file_list( @c std::vector&lt;File&gt;&& ) the vector of files
         */
        Directory(size_t layer,
                  std::string&& name,
                  std::vector<std::unique_ptr<Directory>>&& sub_dirs,
                  std::vector<File>&& file_list);

    public:
        /**
         * @brief Default destructor function
         */
        ~Directory() = default;

        /**
         * @note the copy function and copy assignment operator is explicitly deleted
         */
        Directory(Directory& dir) = delete;
        Directory& operator= (Directory& dir) = delete;

        /**
         * @brief add @c File in current @c Directory object, marking the File is belonging to
         * current directory @c 'const char *'
         *
         * @param file ( @c File&& )
         * @return ( @c Directory& ) The function will return the object itself for chain calling
         */
        Directory& addFile(File&& file) noexcept;

        /**
         * @brief Create a new subdirectory in current @c Directory object, and return its reference
         *
         * @c newSubdirectory() is the only supported way to create a @c SubDirectory instance
         *
         * @param name ( @c std::string&& ) the name of the directory
         * @return ( @c SubDirectory or @c Directory& ) the reference of the directory
         */
        SubDirectory newSubdirectory(std::string&& name) noexcept;

        /**
         * @brief formatted printing all subdirectories(recursively) and files in a tree map
         */
        void print() const;

        /**
         * The @c DirectoryPrinter struct is a friend struct of @c Directory class, since the printer
         * needs the layer and name infomation of current directory
         */
        friend struct DirectoryPrinter;
    };

    /**
     * @brief Derived of class @c Directory , allowing independently constructed
     *
     * Caution @c Directory will be con
     */
    class RootDirectory: public Directory {
        // sign if the object is valid
        bool m_is_valid;
    public:
        /**
         * @brief The default constructor
         *
         * @note Do not use default constructor to construct common @c RootDirectory object,
         * any objects constructed by default constructor are invalid
         */
        RootDirectory();

        /**
         * @brief The recommended constructor
         * @param name ( @c std::string&& ) the name of the rootDirectory
         */
        explicit RootDirectory(std::string&& name);

        /**
         * @brief Default destructor function
         */
        ~RootDirectory() = default;

        /**
         * @brief Explicitly declared move constructor
         *
         * Any @c RootDirectory object will be turned invalid after moved
         */
        RootDirectory(RootDirectory&& other) noexcept;

        /**
         * @brief Explicitly declared move assignment operator
         *
         * Any @c RootDirectory object will be turned invalid after moved
         */
        RootDirectory& operator=(RootDirectory&& other) noexcept;

        /**
         * @return ( @c bool ) sign if the object is valid
         *
         * A @c RootDirectory might be invalid after moved or when returned by function
         * @c readDirectory() which receives a invalid path as parameter
         *
         * The validity of @c RootDirectory object should be checked before their methods are called
         */
        inline bool is_valid() const {
            return m_is_valid;
        }
    };

}


#endif //DIRLATTICE_FILES_AND_DIRS_HPP
