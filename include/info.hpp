///
/// @name @c info.hpp
///
/// Definition of the information text
///

#ifndef DIRLATTICE_INFO_HPP
#define DIRLATTICE_INFO_HPP

namespace DirLattice {

const char* const help_info = R"(
DirLattice v 1.0.0
A command-line tool for printing your project's file structure.

Usage: d-lat <command> [options] [arguments]

Commands:
    print <root_path>   Print the directory tree of a specific path.

Options:
    -h | --help     Show this help message and exit.
    -v | --version  Show the program version number.

Examples:
    .\d-lat print ..\Documents
)";

const char* const version_info = R"(
DirLattice v 1.0.0
)";

const char* const invalid_info
= R"(is not a valid command!

See 'd-lat --help' for help.
)";

const char* result_begin_info = R"(

)";

const char* result_end_info = R"(

)";

}




#endif //DIRLATTICE_INFO_HPP
