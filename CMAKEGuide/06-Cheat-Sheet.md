# 15–16. Modern CMake and quick cheat sheet

| Avoid when possible | Prefer |
|---|---|
| include_directories() | target_include_directories() |
| link_directories() | Imported targets or full library paths |
| link_libraries() | target_link_libraries() |
| add_definitions() | target_compile_definitions() |
| add_compile_options() | target_compile_options() |
| add_link_options() | target_link_options() |
| Global CMAKE_CXX_FLAGS | Target-specific compile options |
| Globally applied dependency flags | Target usage requirements |
| Hardcoded absolute paths | CMake directory variables |
| Manual .lib/.a linking | Named CMake targets |

| Category | Must-know commands |
|---|---|
| Initialization | cmake_minimum_required, project |
| Modularity | add_subdirectory, include, include_guard |
| Targets | add_library, add_executable, target_sources |
| Linking | target_link_libraries, target_link_options |
| Headers | target_include_directories |
| Compilation | target_compile_options, target_compile_features |
| Macros | target_compile_definitions |
| Properties | set_target_properties, get_target_property |
| Variables | set, unset, option, list |
| Logic | if, foreach, while, function, macro |
| Discovery | find_package, find_library, find_path, find_file, find_program |
| External code | FetchContent_Declare, FetchContent_MakeAvailable |
| Files | file, configure_file |
| Automation | add_custom_command, add_custom_target, add_dependencies |
| Testing | enable_testing, add_test, set_tests_properties |
| Distribution | install |

~~~powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
cmake --install build --prefix install
~~~

## Common errors

| Error/symptom | Check |
|---|---|
| Cannot specify include directories for target not built by project | Create target first; check spelling and directory order |
| Target links to Foo::Foo but target was not found | find_package/add_subdirectory before use; imported target visibility |
| Header not found | PUBLIC vs PRIVATE includes, target links and correct path |
| Unresolved symbols | Missing implementation/source, wrong link dependency or ABI |
| Generator does not match previous generator | Use a distinct build directory |
| DLL missing at runtime | Deploy runtime dependency or configure runtime search paths |
| No tests found | enable_testing/include(CTest) at root; BUILD_TESTING; correct build directory |
| Package not found | Install matching architecture/toolchain; CMAKE_PREFIX_PATH or package _DIR |

## Official documentation

- [Commands](https://cmake.org/cmake/help/latest/manual/cmake-commands.7.html)
- [Variables](https://cmake.org/cmake/help/latest/manual/cmake-variables.7.html)
- [Build system](https://cmake.org/cmake/help/latest/manual/cmake-buildsystem.7.html)
- [Generator expressions](https://cmake.org/cmake/help/latest/manual/cmake-generator-expressions.7.html)
- [CLI](https://cmake.org/cmake/help/latest/manual/cmake.1.html)
- [Presets](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html)
- [CTest](https://cmake.org/cmake/help/latest/manual/ctest.1.html)

[Back to index](README.md)

