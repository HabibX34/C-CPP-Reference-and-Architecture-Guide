# 4–5. Variables, scope and CMake language

## 4. Directory variables

| Variable | Meaning |
|---|---|
| CMAKE_SOURCE_DIR | Top-level source directory |
| CMAKE_BINARY_DIR | Top-level build directory |
| CMAKE_CURRENT_SOURCE_DIR | Source directory currently processed |
| CMAKE_CURRENT_BINARY_DIR | Corresponding current binary directory |
| CMAKE_CURRENT_LIST_DIR | Directory containing current list/script |
| CMAKE_CURRENT_LIST_FILE | Full path to current list/script |
| PROJECT_SOURCE_DIR | Source directory of most recent relevant project() |
| PROJECT_BINARY_DIR | Binary directory of that project |

For cmake -S . -B build while processing renderer/CMakeLists.txt, CMAKE_CURRENT_SOURCE_DIR is MyProject/renderer and CMAKE_CURRENT_BINARY_DIR is MyProject/build/renderer. Root paths remain MyProject and MyProject/build. In an included script, CMAKE_CURRENT_LIST_DIR tracks the script's location, unlike CMAKE_CURRENT_SOURCE_DIR. Inside a function, CMAKE_CURRENT_FUNCTION_LIST_DIR identifies where that function was defined.

## 4.1 Compiler and system variables

| Variable | Meaning |
|---|---|
| CMAKE_C_COMPILER | C compiler |
| CMAKE_CXX_COMPILER | C++ compiler |
| CMAKE_CXX_COMPILER_ID | Compiler ID |
| CMAKE_CXX_COMPILER_VERSION | Compiler version |
| CMAKE_CXX_STANDARD | Default C++ standard for new targets |
| CMAKE_C_STANDARD | Default C standard |
| CMAKE_SYSTEM_NAME | Target OS |
| CMAKE_SYSTEM_PROCESSOR | Target CPU architecture |
| CMAKE_BUILD_TYPE | Single-config build type |
| CMAKE_CONFIGURATION_TYPES | Multi-config build types |
| CMAKE_GENERATOR | Build system generator |
| CMAKE_TOOLCHAIN_FILE | Toolchain file, normally set on first configure |
| CMAKE_INSTALL_PREFIX | Installation prefix |
| CMAKE_PREFIX_PATH | Additional package search prefixes |

### 4.2 Output directories

Set before creating targets; these initialize target properties.

~~~cmake
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin") # exe and Windows DLL
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib") # .so/.dylib
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib") # static/import libs
~~~

Multi-config generators normally append Debug/Release to these paths. A generator expression or configuration-specific output property can override that behavior.

## 5. Variables, lists, conditions and reusable logic

~~~cmake
set(APP_NAME MyApplication)
set(SOURCES main.cpp engine.cpp renderer.cpp)
list(APPEND SOURCES window.cpp)
list(REMOVE_ITEM SOURCES window.cpp)
list(LENGTH SOURCES SOURCE_COUNT)
set(MAX_THREADS 8 CACHE STRING "Maximum threads")
# Inside a function or child directory:
# set(MY_VALUE 100 PARENT_SCOPE)
unset(MY_VALUE)
message(STATUS "$ENV{PATH}")
message(STATUS "${APP_NAME}")
~~~

Normal variables are scoped to functions/directories; cache entries persist in CMakeCache.txt across configurations. -D creates or updates cache entries. Avoid FORCE except when deliberately overriding user configuration.

~~~cmake
if(WIN32)
    message(STATUS "Windows")
elseif(APPLE)
    message(STATUS "Apple platform")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(STATUS "Linux")
else()
    message(STATUS "Other platform")
endif()

if(MSVC)
    message(STATUS "Microsoft-compatible compiler mode")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(STATUS "GCC")
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(STATUS "Clang")
endif()
~~~

| Condition | Purpose |
|---|---|
| if(DEFINED VAR) | Variable exists |
| if(TARGET Core) | Target exists |
| if(EXISTS path) | Path exists |
| if(IS_DIRECTORY path) | Directory exists |
| if(A STREQUAL B) | String equality |
| if(A EQUAL B) | Numeric equality |
| if(A GREATER B) | Numeric comparison |
| if(A VERSION_LESS B) | Version comparison |
| if(A MATCHES regex) | Regex comparison |
| if(A AND B), if(A OR B), if(NOT A) | Logic |

~~~cmake
set(MODULES core renderer app)
foreach(MODULE IN LISTS MODULES)
    message(STATUS "Adding ${MODULE}")
    add_subdirectory("${MODULE}")
endforeach()

foreach(INDEX RANGE 0 4)
    message(STATUS "${INDEX}")
endforeach()

set(COUNTER 0)
while(COUNTER LESS 5)
    message(STATUS "${COUNTER}")
    math(EXPR COUNTER "${COUNTER} + 1")
endwhile()
~~~

### 5.1 Functions and macros

~~~cmake
function(configure_target TARGET_NAME)
    target_compile_features(${TARGET_NAME} PUBLIC cxx_std_23)
    set_target_properties(${TARGET_NAME} PROPERTIES CXX_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE /W4)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_library(Core STATIC core.cpp)
configure_target(Core)
add_executable(App main.cpp)
configure_target(App)

macro(print_target TARGET_NAME)
    message(STATUS "Target: ${TARGET_NAME}")
endmacro()
print_target(Core)
~~~

Functions create a new variable scope with local arguments; macros substitute arguments and run in caller scope. Prefer functions for reusable logic. include_guard(GLOBAL) prevents repeatedly including a common module.

[Back to index](README.md)

