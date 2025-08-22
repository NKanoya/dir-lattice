# DirLattice

DirLattice is a program that displays files and directories in a tree-like structure, providing a clear overview of the organization of a given path.

## Use DirLattice

First, open a command-line interface on your system. On Windows, this can be done by launching PowerShell or Command Prompt from the Start Menu.

Next, use the `cd` (change directory) command to navigate to the folder containing d-lat.exe.

For example, if the program is located in `D:\test\d-lat.exe`, execute:
```bash
# For Windows (PowerShell)
cd D:\test
```

After navigating to the correct directory, you can run the program using:

```bash
.\d-lat --version
```

If a specific version is returned, you can start using DirLattice.

## Print Directory Tree

The primary function of DirLattice is to display a hierarchical tree of files and directories. This can be accomplished using the `print` command.
```bash
.\d-lat print <path>
```

- `path` : absolute path of the target directory


```bash
# convert the paths to your actual paths
.\d-lat print D:\Program\DirLattice
```
The output will show all files and folders in a tree-like format, making it easier to visualize the organization of the directory.

An example output is as follows:

```
D:\Project\2025\DirLattice\
├── include\
│   ├── command.hpp
│   ├── files_and_dirs.hpp
│   ├── info.hpp
│   ├── print_dir.hpp
│   └── read_dir.hpp
├── resources\
│   └── help.txt
├── src\
│   ├── command\
│   │   ├── CMakeLists.txt
│   │   └── command.cpp
│   ├── file_tree_core\
│   │   ├── CMakeLists.txt
│   │   └── files_and_dirs.cpp
│   ├── print_dir\
│   │   ├── CMakeLists.txt
│   │   └── print_dir.cpp
│   ├── read_dir\
│   │   ├── CMakeLists.txt
│   │   └── read_dir.cpp
│   └── main.cpp
├── test\
│   ├── files_and_dirs\
│   │   ├── CMakeLists.txt
│   │   └── test_files_and_dirs.cpp
│   ├── read_dir\
│   │   ├── CMakeLists.txt
│   │   └── test_read_dir.cpp
│   └── test.hpp
├── .gitignore
├── CMakeLists.txt
└── readme.md
```

## Others

Use the -h or --help option to display help information:

```bash
.\d-lat bash
```

