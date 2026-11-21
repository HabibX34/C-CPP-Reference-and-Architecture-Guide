# ============================================================================
# CMAKE GUIDE | EXECUTABLE
# ============================================================================
add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE
    MyProject::Options MyProject::Warnings MyProject::Core
)
if(TARGET MyProject::Renderer)
    target_link_libraries(MyApp PRIVATE MyProject::Renderer)
    target_compile_definitions(MyApp PRIVATE HAS_RENDERER=1)
else()
    target_compile_definitions(MyApp PRIVATE HAS_RENDERER=0)
endif()

# Post-build copying example. Asset-only changes do not trigger relinking.
add_custom_command(TARGET MyApp POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${PROJECT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:MyApp>/assets"
    COMMENT "Copying application assets"
    VERBATIM
)
install(TARGETS MyApp RUNTIME DESTINATION bin)
install(DIRECTORY "${PROJECT_SOURCE_DIR}/assets/" DESTINATION bin/assets)

