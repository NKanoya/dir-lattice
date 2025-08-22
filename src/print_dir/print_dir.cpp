///
/// @name @c print_dir.cpp
///
/// Implementations of the classes generating and storing origin symbols and characters.
/// @see Declaration in @c include/print_dir.hpp
///

#include "../../include/files_and_dirs.hpp"
#include <iostream>
#include <cassert>
#include "../../include/print_dir.hpp"


namespace DirLattice {

    const OriginSymbol SymbolStruct::origin_syms = {};
    const std::string SymbolStruct::horizontal_line_ = "─";
    unsigned int SymbolStruct::property_width = 4;

    SymbolStruct syms_list{};

    auto& osm = std::cout;

    const std::string& OriginSymbol::operator[](DirLattice::symbols type) const noexcept {
        // Bounds check
        // assert(static_cast<size_t>(type) < 4 && "No such symbol in list OriginSymbol");
        return mark_struct_origin_[static_cast<size_t>(type)];
    }

    std::string SymbolStruct::multiply_string_(const std::string &str, unsigned int times) {
        std::string temp;
        temp.reserve(str.size() * times);
        for(unsigned int i = 0; i < times; i++){
            temp.append(str);
        }
        return temp;
    }

    void SymbolStruct::refresh_marks_() {
        mark_struct_[static_cast<int>(sym::normal_entry)] =
                origin_syms[sym::normal_entry] + multiply_string_(horizontal_line_, property_width - 2);
        mark_struct_[static_cast<int>(sym::last_entry)] =
                origin_syms[sym::last_entry] + multiply_string_(horizontal_line_, property_width - 2);
        mark_struct_[static_cast<int>(sym::passing)] =
                origin_syms[sym::passing] + multiply_string_(" ", property_width - 2);
        mark_struct_[static_cast<int>(sym::space)] =
                origin_syms[sym::space] + multiply_string_(" ", property_width - 2);
    }

    void SymbolStruct::update_width(unsigned int width) noexcept  {
        if(width < 4) width = 4;
        property_width = width;
        refresh_marks_();
    }

    /*
     * Implementation of methods of class DirectoryPrinter
     */

    void DirectoryPrinter::printDirectory(const DirLattice::Directory &directory) {

        // Traverse all subdirectories
        for(auto dir_it = directory.sub_dirs.cbegin();
            dir_it != directory.sub_dirs.cend(); ++dir_it
        ) {
            auto& current_dir = *(*(dir_it));
            for(int i = 1; i <= directory.layer; ++i) {
                if(layer_status[i] == last_entry)
                    osm << syms_list[sym::space] << ' ';
                else {
                    osm << syms_list[sym::passing] << ' ';
                }
            }

            // If there is no file, then the last directory is the last entry
            if(directory.file_list.empty() && dir_it == directory.sub_dirs.cend() - 1){
                // FIX 25-08-22: size check
                if(layer_status.size() <= current_dir.layer){
                    layer_status.resize(current_dir.layer + 1);
                }
                layer_status[current_dir.layer] = last_entry;
                osm << syms_list[sym::last_entry] << ' ';
            }
            else {
                // FIX 25-08-22: size check
                if(layer_status.size() <= current_dir.layer){
                    layer_status.resize(current_dir.layer + 1);
                }
                layer_status[current_dir.layer] = normal_entry;
                osm << syms_list[sym::normal_entry] << ' ';
            }

            // Print the directory name
            osm << current_dir.name << "\\\n";

            // Recursion to all subdirectories
            this -> printDirectory(current_dir);
        }

        // Traverse all files
        for(auto file_it = directory.file_list.cbegin();
            file_it != directory.file_list.cend(); ++file_it
        ) {
            for(int i = 1; i <= directory.layer; ++i) {
                // assert(i < layer_status.size());
                if(layer_status[i] == last_entry)
                    osm << syms_list[sym::space] << ' ';
                else {
                    osm << syms_list[sym::passing] << ' ';
                }
            }
            if(file_it == directory.file_list.cend() - 1)
                osm << syms_list[sym::last_entry] << ' ';
            else
                osm << syms_list[sym::normal_entry] << ' ';
            // Name
            osm << file_it -> name << '\n';
        }
    }

    /*
     * Implementation of method 'print()' in class Directory
     */

    void Directory::print() const {
        osm << this -> name << "\\\n";
        auto dir_prt = std::make_unique<DirectoryPrinter>();
        dir_prt -> printDirectory(*this);
        std::flush(osm);
    }

}