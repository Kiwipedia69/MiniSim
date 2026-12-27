cmake_minimum_required(VERSION 3.20)

project(MiniSim VERSION 0.1.0 LANGUAGES CXX)

add_library(minisim_core
    src/Simulation.cpp
    src/MassSpringDamper.cpp
    src/EulerSolver.cpp
    src/RK4Solver.cpp
)

target_include_directories(minisim_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(minisim_core PUBLIC
    cxx_std_17
)

target_compile_options(minisim_core PRIVATE
    -Wall -Wextra -Wpedantic
)

add_executable(minisim_example
    examples/main.cpp
)

target_link_libraries(minisim_example PRIVATE
    minisim_core
)

target_compile_options(minisim_example PRIVATE
    -Wall -Wextra -Wpedantic
)

option(MINISIM_BUILD_TESTS "Build MiniSim tests" OFF)

if(MINISIM_BUILD_TESTS)
    enable_testing()

    find_package(GTest CONFIG REQUIRED)

    add_executable(minisim_tests
        tests/test_mass_spring_damper.cpp
        tests/test_euler_solver.cpp
        tests/test_rk4_solver.cpp
        tests/test_simulation.cpp
    )

    target_link_libraries(minisim_tests PRIVATE
        minisim_core
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(minisim_tests)
endif()