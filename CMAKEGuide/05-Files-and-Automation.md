# 10–11. File operations and custom commands

## 10. File management

~~~cmake
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/assets")
file(COPY "${CMAKE_SOURCE_DIR}/assets/logo.png" DESTINATION "${CMAKE_BINARY_DIR}/assets")
file(READ "config.txt" CONFIG_CONTENT)
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/output.txt" "Hello World")
file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/output.txt" "\nNew line")
file(REMOVE "${CMAKE_CURRENT_BINARY_DIR}/temporary.txt")
file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
~~~

These are independent examples, not a single runnable script. file() generally runs at configure time; prefer explicit target_sources() over globbing for predictable source management.

### 10.1 Generate headers with configure_file()

~~~cmake
configure_file(config.hpp.in "${CMAKE_CURRENT_BINARY_DIR}/generated/config.hpp" @ONLY)
target_include_directories(Core PUBLIC "${CMAKE_CURRENT_BINARY_DIR}/generated")
~~~

config.hpp.in:

~~~cpp
#pragma once
#define PROJECT_NAME "@PROJECT_NAME@"
#define PROJECT_VERSION "@PROJECT_VERSION@"
#define VERSION_MAJOR @PROJECT_VERSION_MAJOR@
#define VERSION_MINOR @PROJECT_VERSION_MINOR@
#define VERSION_PATCH @PROJECT_VERSION_PATCH@
#cmakedefine01 ENABLE_LOGGING
~~~

@ONLY limits substitution to @VAR@ references, while #cmakedefine01 generates a numeric 0/1 macro. The generated header belongs in the build tree.

## 11. Custom build commands

### 11.1 Post-build command

~~~cmake
add_custom_command(TARGET MyApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:MyApp>/assets"
    COMMENT "Copying application assets"
    VERBATIM
)
~~~

Define target-form custom commands in the same directory as the target. POST_BUILD does not run when the target is already up-to-date; use OUTPUT/DEPENDS or a separate target for independently changing generated inputs.

### 11.2 Output-based generation

~~~cmake
add_custom_command(
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/generated.txt"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/input.txt"
        "${CMAKE_CURRENT_BINARY_DIR}/generated.txt"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/input.txt"
    VERBATIM
)
add_custom_target(generate_file DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/generated.txt")
~~~

### 11.3 Custom target

~~~cmake
add_custom_target(print_information
    COMMAND ${CMAKE_COMMAND} -E echo "Building ${PROJECT_NAME}"
    VERBATIM
)
~~~

~~~powershell
cmake --build build --target print_information
~~~

A custom target has no output of its own and is always considered out of date. Use ALL to include it in the default build, if appropriate.

| Portable utility | Purpose |
|---|---|
| cmake -E echo | Print text |
| cmake -E copy | Copy files |
| cmake -E copy_directory | Copy folders |
| cmake -E copy_if_different | Copy changed files |
| cmake -E make_directory | Create directories |
| cmake -E rm | Remove files |
| cmake -E rename | Rename/move |
| cmake -E env | Run command with modified environment |
| cmake -E touch | Update timestamps |
| cmake -E time | Time command |
| cmake -E tar | Create/extract archives |

Use cmake -E help for the installed version's command list. Prefer these over OS-specific shell commands for cross-platform builds.

[Back to index](README.md)

