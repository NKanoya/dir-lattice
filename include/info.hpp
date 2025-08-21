//
// TODO: Implement the file reading logic here.
//

#ifndef DIRLATTICE_INFO_HPP
#define DIRLATTICE_INFO_HPP

namespace DirLattice {

const char* const help_info = R"(
DirLattice v 1.0.0\n
A command-line tool for printing your project's file structure.\n
\n
Usage: d-lat <command> [options] [arguments]\n
\n
Commands:\n
  print <root_path>   Print the directory tree of a specific path.\n
\n
Options:\n
  -h | --help     Show this help message and exit.\n
  -v | --version  Show the program version number.\n
)";

const char* const version_info = R"(
DirLattice v 1.0.0
)";


}




#endif //DIRLATTICE_INFO_HPP
