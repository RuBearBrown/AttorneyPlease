# AttorneyPlease

The "gdextension-cpp-template" is the reccomended GoDot - C++ template from [https://github.com/godotengine/godot-cpp-template.git]. This is where we will be working on.

The project itself is in `"AttroneyPlease/godot-cpp-template/project"` and any C++ code to be written is in `"AttroneyPlease/godot-cpp-template/src"`.

# Requirements

## scons through Python
To compile C++ and implement it into GoDot, "scons" will be needed for each new changes. It is a python build tool, installed through `pip install scons`. Which means you need to have Python installed as well.

After cloning the repository, type `scons` in the terminal in the `"AttroneyPlease/godot-cpp-template"` directory.

## initialize module
If you encounter an error with `scons` or open any C++ file in the `"godot-cpp-template/src"` where any `#include` has an unrecognized path, do `git submodule update --init --recursive` on the same `"AttroneyPlease/godot-cpp-template"` directory before trying `scons` again.

# Modifying and adding C++ files that that are not on the surface src folder.
Before you go ahead with adding or changing any C++ files inside `"AttroneyPlease/godot-cpp-template/src/AnotherFolder"` to organize each code or other purposes, make sure that the directory that you are modifying in is included in the SConstruct file. 

In the SConstruct file, look for the `sources = Glob("src/*.cpp")` (Line 41 as of recently) and make sure to add `sources.extend(Glob("src/NewFolderName/*.cpp"))` to let `scons` compile your C++ code.
