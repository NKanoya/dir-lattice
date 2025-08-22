///
/// @name @c command.cpp
///
/// Implementations of the classes that are functions of command processes
/// @see Declaration in @c include/command.hpp
///

#include "../../include/files_and_dirs.hpp"
#include "../../include/info.hpp"
#include "../../include/command.hpp"
#include "../../include/read_dir.hpp"
#include <iostream>
#include <string_view>

namespace DirLattice {

    command_function CommandMap::do_command(const std::string_view& command_arg)  {
        for(auto[command_name, operation] : com_map){
            if(command_name == command_arg){
                return operation;
            }
        }
        return nullptr;
    }

    // Received command '--help' or '--h'
    void command_help(const char * argv[]){
        std::cout << DirLattice::help_info << std::endl;
    }

    // Received command '--version' or '-v'
    void command_version(const char * argv[]){
        std::cout << DirLattice::version_info << std::endl;
    }

    // Received invalid command
    void command_invalid(const char * argv[]){
        std::cout << '\'' << argv[1]<< "\' ";
        std::cout << DirLattice::invalid_info << std::endl;
    }

    // Received command 'print'
    void command_print_path(const char * argv[]){
        std::cout << DirLattice::result_begin_info;

        RootDirectory root = DirLattice::readDirectory(argv[2]);
        root.print();

        std::cout << DirLattice::result_end_info;
    }

}
