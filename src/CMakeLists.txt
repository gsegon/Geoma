add_library(geoma INTERFACE)
target_sources(geoma INTERFACE
        include/geoma/geoma.h
        include/geoma/algorithms.h
)

target_include_directories(geoma INTERFACE include)

# Treat all enabled warnings as errors.
set_target_properties(geoma PROPERTIES
        COMPILE_WARNING_AS_ERROR ON
)

# Enable additional warnings.
if(MSVC)
    target_compile_options(geoma INTERFACE
            /W4
    )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(geoma INTERFACE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wsign-conversion
            -Wshadow
    )
endif()

if (BUILD_TESTING)
    add_subdirectory(test)
endif ()