# ============================================================================
# CMAKE GUIDE | CORE STATIC LIBRARY
# ============================================================================
add_library(Core STATIC)
add_library(MyProject::Core ALIAS Core)
target_sources(Core PRIVATE src/core.cpp)
configure_file(config.hpp.in "${CMAKE_CURRENT_BINARY_DIR}/generated/config.hpp" @ONLY)
target_include_directories(Core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_BINARY_DIR}/generated"
)
target_link_libraries(Core PUBLIC MyProject::Options PRIVATE MyProject::Warnings)
set_target_properties(Core PROPERTIES POSITION_INDEPENDENT_CODE ON)

