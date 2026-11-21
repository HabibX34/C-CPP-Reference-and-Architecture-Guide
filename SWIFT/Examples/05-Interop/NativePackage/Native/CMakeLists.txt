cmake_minimum_required(VERSION 3.24)
project(GuideNative VERSION 1.0 LANGUAGES C CXX)
add_library(GuideNative SHARED guide.cpp)
target_compile_features(GuideNative PUBLIC cxx_std_20)
target_include_directories(GuideNative PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
set_target_properties(GuideNative PROPERTIES CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN YES)
if(APPLE)
  set_target_properties(GuideNative PROPERTIES FRAMEWORK TRUE
    FRAMEWORK_VERSION A MACOSX_FRAMEWORK_IDENTIFIER org.reference.GuideNative
    PUBLIC_HEADER "include/guide.h;include/GuideNative.h"
    XCODE_ATTRIBUTE_DEFINES_MODULE YES)
endif()
find_package(Threads REQUIRED)
target_link_libraries(GuideNative PRIVATE Threads::Threads)
install(TARGETS GuideNative FRAMEWORK DESTINATION . LIBRARY DESTINATION lib PUBLIC_HEADER DESTINATION include)
