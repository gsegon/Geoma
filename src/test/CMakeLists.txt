include(CTest)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
)

FetchContent_MakeAvailable(googletest)

set(INSTALL_GTEST OFF CACHE BOOL "Disable GoogleTest installation" FORCE)

add_executable(test_algorithms
    test_algorithms_normalize.cpp
    test_algorithms_canonicalize.cpp
    test_algorithms_verify_equal.cpp
    test_algorithms_find_transform.cpp
    test_algorithms_rotational_symmetry.cpp
    test_user_customization_point.h
)

target_link_libraries(test_algorithms PRIVATE GTest::gtest_main geoma)