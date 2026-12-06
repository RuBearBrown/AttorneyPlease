# AttorneyPlease

There are two folders here. The "gdextension_cpp_example" folder is from the [https://docs.godotengine.org/en/stable/tutorials/scripting/cpp/gdextension_cpp_example.html] guide.

The "gdextension-cpp-template" is the reccomended template from the same tutorial located in [https://github.com/godotengine/godot-cpp-template.git]. This is where we will be working on.

The project itself is in `"godot-cpp-template/project"` and any CPP code is in `"godot-cpp-template/src"`.

# Requirements

## scons through Python
To compile CPP and implement it into GoDot, "scons" will be needed which is a python build tool, isntalled through `pip install scons`. Which means you need to have Python isntalled as well.

Before you do anything, type `scons` in the terminal in the `"godot-cpp-template"` directory.

## initialize module
If you encounter an error with `scons` or open any CPP file in the `"godot-cpp-template/src"` and any `#include` has an unrecognized path, do `git submodule update --init` on the same `"godot-cpp-template"` directory before trying `scons` again.

