add_executable(UnitTests
    test_calculator.cpp
    test_counter.cpp
    test_factorial_constexpr.cpp
    test_factorial.cpp
)

target_link_libraries(UnitTests
    PRIVATE
        CalculatorLib
        CounterLib
        FactorialLib
        GTest::gtest_main
        ProjectOptions
)

# `setarch --addr-no-randomize` disables randomization of the virtual address space (ASLR)
# This is required when:
#  1) the compiler is GCC, and
#  2) thread sanitizer is enabled, and
#  3) the environment is a Docker container.
# Otherwise the test binary will throw "FATAL: ThreadSanitizer: unexpected memory mapping"
# This is NOT required on a virtual machine, like a GitHub Actions runner
if(ENABLE_TSAN AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(STATUS "GCC + TSan: Address Space Layout Randomization disabled")
    set_target_properties(UnitTests PROPERTIES
        CROSSCOMPILING_EMULATOR "setarch;${CMAKE_SYSTEM_PROCESSOR};--addr-no-randomize"
    )
endif()

include(GoogleTest)
gtest_discover_tests(UnitTests)
