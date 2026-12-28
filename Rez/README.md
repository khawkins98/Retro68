Rez Resource Compiler
=====================

A reimplementation of the classic Rez resource compiler.


Known Bugs & Limitations
-----------------

* `$ABCD` alternate syntax for hex numbers is not supported
* hex strings not supported
* Other than in Apple Rez, the preprocessor is case sensitive.

## Build dependencies

`--depfile path` writes Make-compatible dependencies for the primary `-o`
output after a successful compilation. Dependencies include the input files,
active preprocessor includes (including nested and macro-expanded includes),
`$$read` files, and `--copy`/`--data` inputs. Appending to the existing output
is deliberately not recorded as a dependency on itself. A failed compilation
removes the old depfile. `--cc` files are additional outputs, not inputs.

The CMake application and native-driver helpers use depfiles with Ninja and
Makefiles on CMake 3.20 or newer, and Xcode/Visual Studio 2012 or newer on
CMake 3.21 or newer. Other combinations conservatively rebuild resources on
each build. This fallback preserves correctness but does not provide no-op
incremental builds. No interface-library update is required.

Host build regression checks need Python 3 and a host C compiler:

```
python3 Rez/Test/BuildDependencies.py --rez /path/to/Rez \
    --module cmake/add_application.cmake --generator "Unix Makefiles"
python3 Rez/Test/BuildDependencies.py --rez /path/to/Rez \
    --module cmake/add_application.cmake --generator Ninja
```
