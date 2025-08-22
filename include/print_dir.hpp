///
/// @name @c print_dir.hpp
///
/// Declarations of the classes generating and storing origin symbols and characters
///
/// @class @c OriginSymbol stores the origin marks
/// @class @c SymbolStruct generates the marks into basic characters based on the property of width
/// @class @c DirectoryPrinter a layer-status-possessing printer of a directory
/// @enum @c symbols literal indexes for the symbol list
///
/// @see implementations in @c src/print_dir/print_dir.cpp
///

#ifndef DIRLATTICE_PRINT_DIR_HPP
#define DIRLATTICE_PRINT_DIR_HPP

namespace DirLattice {

    /**
     * @enum symbols
     *
     * @brief enum class used for literal indexes in the symbol lists, \n
     * including 4 status: normal_entry / last_entry / passing / space
     *
     * @note using briefly as 'sym'
     * @see DirLattice::OriginSymbols
     */
    enum class symbols {
        normal_entry = 0,
        last_entry = 1,
        passing = 2,
        space = 3
    };
    using sym = symbols;


    /**
     * @class OriginSymbol
     * @brief A inner class that stores basic box drawing structures
     */
    class OriginSymbol {
    protected:
        // A string array storing basic box drawing origin symbols
        static const std::string mark_struct_origin_[4];
    public:
        /**
         * @brief overloading <code>operator[]</code> , syntactic sugar for more
         * flexibly getting box drawing symbols
         *
         * @param type (enum symbols) the specific symbol type
         * @return (const string&) reference of the particular complete characters
         */
        const std::string& operator[](symbols type) const noexcept;
    };

    // Initialization of the array of basic box drawing origin symbols
    const std::string OriginSymbol::mark_struct_origin_[] = {
            "├",   // normal_entry: a sign of branch
            "└",   // last_entry: a sign of corner
            "│",   // passing: a sign of disjointed passing line
            " "    // space: literally space
    };

    /**
     * @class SymbolStruct
     * @brief Generate and store the complete form of the box-drawing characters
     *
     * The complete characters are based on the basic symbols in class OriginSymbol
     * and horizontal line, both reserved for adding multiple styles
     *
     * The width of character depends on the static property: width
     */
    class SymbolStruct {
    // Private static properties
    private:
        static const OriginSymbol origin_syms;         // An OriginSymbol instance to get basic symbols
        static const std::string horizontal_line_;     // Storing symbol of the horizontal line
        static unsigned int property_width;            // Property: width of the full

    // Private non-static properties
    private:
        unsigned int internal_width_;    // current width property used in internal object
        std::string mark_struct_[4];     // Complete box-drawing characters having been generated

    // Private methods
    private:
        /**
         * @brief A tool function for repeating a string in several times
         * @param str(const string&) the repeated string
         * @param times(unsigned int) a specified number of times
         * @return (std::string) a new string that repeats the input string in the specified number of times
         */
        static std::string multiply_string_(const std::string& str, unsigned int times);

        /**
         * @breif Used to generate or regenerate characters based on the specified property width
         *
         * Called internally when the width property has been changed
         */
        void refresh_marks_();

        /**
         * Constructor for generating the complete characters in the array
         * @param width the new property width
         */
        void update_width(unsigned int width = 4) noexcept;

    // Public methods
    public:

        /**
         * Change the global property of the width of the character
         * @param new_width the new value of width
         */
        inline static void change_property_width(unsigned int new_width) noexcept {
            property_width = new_width;
        }

        /**
         * @brief overloading operator[], syntactic sugar to get the complete characters
         *
         * @param type (enum symbols) the specific symbol type
         * @return (const string&) reference of the particular complete characters
         */
        inline const std::string& operator[](const symbols type) {
            if (property_width == internal_width_)
                return mark_struct_[static_cast<size_t>(type)];
            else {
                update_width(property_width);
                return mark_struct_[static_cast<size_t>(type)];
            }
        }

        /**
         * Constructor for generating the complete characters in the array
         */
        explicit SymbolStruct() noexcept {
            update_width(property_width);
        }
    };

    /**
     * @brief a functor that executes the output command
     *
     * The layer status(if it's the last entry of that layer of directory) will be recorded
     * during recursion
     */
    struct DirectoryPrinter {
        /**
         * @enum LayerStatus
         *
         * @brief recognizing two status of the entry status
         */
        enum class LayerStatus {
            normal_entry = 0,
            last_entry = 1,
        };
        // using non-namespace form inside the struct
        LayerStatus normal_entry = LayerStatus::normal_entry;
        LayerStatus last_entry = LayerStatus::last_entry;

        // A status storing vector
        // Record if every layer of the directory are the last entry
        std::vector<LayerStatus> layer_status;

        /**
         * @brief Default constructor of the struct, create a initial vector of layer status
         */
        DirectoryPrinter() : layer_status({last_entry}) {}

        /**
         * @brief a recursive function for outputting the subdirectories and files
         *
         * @param directory (const Directory&) the function will output all its subdirectories and files
         */
        void printDirectory(const Directory& directory);
    };

}

#endif //DIRLATTICE_PRINT_DIR_HPP
