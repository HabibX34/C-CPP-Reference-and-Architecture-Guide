# ============================================================================
# CMAKE GUIDE | SHARED COMPILER OPTIONS
# ============================================================================
include_guard(GLOBAL)

add_library(ProjectOptions INTERFACE)
add_library(MyProject::Options ALIAS ProjectOptions)
target_compile_features(ProjectOptions INTERFACE cxx_std_23)
target_compile_definitions(ProjectOptions INTERFACE
    $<$<CONFIG:Debug>:DEBUG_MODE>
    $<$<BOOL:${ENABLE_LOGGING}>:ENABLE_LOGGING>
)

add_library(ProjectWarnings INTERFACE)
add_library(MyProject::Warnings ALIAS ProjectWarnings)
if(MSVC)
    target_compile_options(ProjectWarnings INTERFACE /W4 /permissive-)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ProjectWarnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

