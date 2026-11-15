include(CheckCXXSourceCompiles)
set(CMAKE_REQUIRED_LIBRARIES Threads::Threads)

set(CMAKE_CXX_STANDARD 20)
check_cxx_source_compiles(
    "#include <format>\nint main() { return std::format(\"{}\", 1).empty(); }"
    GUIDE_HAS_FORMAT)
check_cxx_source_compiles(
    "#include <thread>\n#include <semaphore>\n#include <latch>\n#include <barrier>\nint main() { std::jthread t([]{}); std::counting_semaphore<1> s(1); std::latch l(0); std::barrier b(1); }"
    GUIDE_HAS_CONCURRENCY)

set(CMAKE_CXX_STANDARD 23)
check_cxx_source_compiles(
    "#include <print>\nint main() { std::print(\"{}\", 1); std::println(\"{}\", 1); }"
    GUIDE_HAS_PRINT)
check_cxx_source_compiles(
    "#include <expected>\nint main() { std::expected<int,int> x(1); return x.value()-1; }"
    GUIDE_HAS_EXPECTED)
check_cxx_source_compiles(
    "#include <functional>\nint main() { std::move_only_function<int()> f([]{return 0;}); return f(); }"
    GUIDE_HAS_MOVE_ONLY_FUNCTION)
check_cxx_source_compiles(
    "#include <bit>\nint main() { return std::byteswap(0u); }"
    GUIDE_HAS_BYTESWAP)
set(CMAKE_CXX_STANDARD 20)

option(GUIDE_ENABLE_MSVC_C11_ATOMICS
       "Compile C11 atomic examples with the experimental MSVC atomics switch" OFF)

function(guide_example name standard)
    add_executable(${name} ${ARGN})
    set_target_properties(${name} PROPERTIES CXX_STANDARD ${standard})
    target_link_libraries(${name} PRIVATE Threads::Threads)
    if(MSVC)
        target_compile_options(${name} PRIVATE
            $<$<COMPILE_LANGUAGE:CXX>:/EHsc> /W4)
    else()
        target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    if(WIN32)
        target_compile_definitions(${name} PRIVATE
            UNICODE _UNICODE _WIN32_WINNT=0x0A00)
    endif()
endfunction()

function(guide_foundation id standard)
    if((id STREQUAL "1_01_04" OR id STREQUAL "1_01_05") AND NOT GUIDE_HAS_PRINT)
        message(STATUS "Skipping ${id}: the standard library lacks <print>")
        return()
    elseif(id STREQUAL "1_01_22" AND NOT GUIDE_HAS_FORMAT)
        message(STATUS "Skipping ${id}: the standard library lacks <format>")
        return()
    elseif(id MATCHES "^1_06_" AND NOT GUIDE_HAS_CONCURRENCY)
        message(STATUS "Skipping ${id}: this library lacks the required concurrency facilities")
        return()
    elseif(id STREQUAL "1_03_21" AND NOT GUIDE_HAS_EXPECTED)
        message(STATUS "Skipping ${id}: the standard library lacks <expected>")
        return()
    elseif(id STREQUAL "1_05_14" AND NOT GUIDE_HAS_MOVE_ONLY_FUNCTION)
        message(STATUS "Skipping ${id}: move_only_function is unavailable")
        return()
    elseif(id STREQUAL "1_07_05" AND NOT GUIDE_HAS_BYTESWAP)
        message(STATUS "Skipping ${id}: byteswap is unavailable")
        return()
    elseif(id MATCHES "^1_07_(15|16|17)$" AND MSVC AND NOT GUIDE_ENABLE_MSVC_C11_ATOMICS)
        message(STATUS "Skipping ${id}: enable GUIDE_ENABLE_MSVC_C11_ATOMICS to opt in")
        return()
    endif()
    guide_example(guide_${id} ${standard} ${ARGN})
    if(id MATCHES "^1_07_(15|16|17)$" AND MSVC)
        target_compile_options(guide_${id} PRIVATE /experimental:c11atomics)
    endif()
endfunction()

function(guide_fixture name filename content)
    set(directory "${CMAKE_CURRENT_BINARY_DIR}/fixtures/${name}")
    file(MAKE_DIRECTORY "${directory}")
    file(MAKE_DIRECTORY "${directory}/assets")
    file(WRITE "${directory}/assets/${filename}" "${content}")
endfunction()

function(guide_test name)
    if(NOT BUILD_TESTING OR NOT TARGET ${name})
        return()
    endif()
    cmake_parse_arguments(TEST "" "INPUT;STDOUT;STDERR" "ARGS" ${ARGN})
    set(directory "${CMAKE_CURRENT_BINARY_DIR}/fixtures/${name}")
    file(MAKE_DIRECTORY "${directory}")
    set(script "set(ARGUMENTS [==[${TEST_ARGS}]==])\n")
    if(DEFINED TEST_INPUT)
        string(APPEND script "set(INPUT_FILE [==[${directory}/assets/${TEST_INPUT}]==])\n")
    endif()
    if(DEFINED TEST_STDOUT)
        string(APPEND script "set(EXPECTED_STDOUT [==[${TEST_STDOUT}]==])\n")
    endif()
    if(DEFINED TEST_STDERR)
        string(APPEND script "set(EXPECTED_STDERR [==[${TEST_STDERR}]==])\n")
    endif()
    string(APPEND script "include([==[${CMAKE_CURRENT_FUNCTION_LIST_DIR}/RunExample.cmake]==])\n")
    file(GENERATE OUTPUT "${directory}/run-$<CONFIG>.cmake" CONTENT "${script}")
    add_test(NAME ${name}
        COMMAND "${CMAKE_COMMAND}"
            "-DEXAMPLE=$<TARGET_FILE:${name}>"
            "-DCASE_DIRECTORY=${directory}"
            -P "${directory}/run-$<CONFIG>.cmake")
    set_tests_properties(${name} PROPERTIES TIMEOUT 20)
endfunction()
