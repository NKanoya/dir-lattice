///
/// @name @c main.cpp
///
/// Main processes\n
///
/// Receiving the command-line argument and executes specific command process
///
/// @see Commands functions are declared in @c include/command.hpp
///

/* Only For Test

// For the declaration of test functions
#include "../test/test.hpp"

// Omit the namespace of test functions
using namespace test_file_tree_print_;

*/

// For commands' functions
#include "../include/command.hpp"

using namespace DirLattice;

int main(int argc, const char* argv[]) {

    // Inadequate arguments
    if(argc < 2) {
        const char * empty = "";
        const char * empty_argv[2] = {empty,empty};
        CommandMap::do_command("invalid")(empty_argv);
        return 1;
    }

    if(auto com = CommandMap::do_command(argv[1])){
        com(argv);
        return 0;
    } else {
        CommandMap::do_command("invalid")(argv);
        return 1;
    }

}