# Calculator Library
add_library(CalculatorLib calculator.cpp)
target_include_directories(CalculatorLib PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(CalculatorLib PRIVATE ProjectOptions)

# Factorial Library (test constexpr)
add_library(FactorialLib factorial.cpp)
target_include_directories(FactorialLib PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(FactorialLib PRIVATE ProjectOptions)

# Counter Library (test concurrency)
add_library(CounterLib counter.cpp)
target_include_directories(CounterLib PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(CounterLib PRIVATE ProjectOptions)

# Main Application
add_executable(App main.cpp)
target_link_libraries(App
    PRIVATE
        CalculatorLib
        CounterLib
        FactorialLib
        ProjectOptions
)