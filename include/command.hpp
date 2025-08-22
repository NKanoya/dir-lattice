///
/// @name @c command.hpp
///
/// Declarations of the functions of command processes
///
/// @fn @c command_help() / @c command_version() / @c command_invalid() / @c command__print_path()
///
/// @note the command processes in this .hpp scope do not contain any validity check, which
/// is conducted in @c src/main.cpp
///
/// @see implementations in @c src/command/command.cpp
///

#ifndef DIRLATTICE_COMMAND_HPP
#define DIRLATTICE_COMMAND_HPP

#include <array>
#include <string_view>

namespace DirLattice{

    using command_function = void(*)(const char*[]);

    // Received command '-h' or '--help'
    void command_help(const char* argv[]);

    // Received command '-v' or '--version'
    void command_version(const char* argv[]);

    // Received invalid command
    void command_invalid(const char* argv[]);

    // Received command 'print'
    void command_print_path(const char* argv[]);

    struct CommandMap {
        static constexpr std::array<
                std::pair<std::string_view, command_function>, 6
        > com_map {{
                {"print", DirLattice::command_print_path},
                {"--version", DirLattice::command_version},
                {"-v", DirLattice::command_version},
                {"--help", DirLattice::command_help},
                {"-h", DirLattice::command_help},
                {"invalid", DirLattice::command_invalid}
        }};

        static command_function do_command(const std::string_view& command_arg);
    };

    constexpr CommandMap command_map{};

}

#endif //DIRLATTICE_COMMAND_HPP
