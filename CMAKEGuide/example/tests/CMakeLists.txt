# ============================================================================
# CMAKE GUIDE | CTEST
# ============================================================================
add_executable(CoreTests core_test.cpp)
target_link_libraries(CoreTests PRIVATE MyProject::Core MyProject::Warnings)
add_test(NAME Core.Test COMMAND CoreTests)
set_tests_properties(Core.Test PROPERTIES TIMEOUT 30)

