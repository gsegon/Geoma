
set(GEOMA_NAMESPACE "geoma" CACHE STRING "Namespace used by Geoma")
mark_as_advanced(GEOMA_NAMESPACE)

add_library(geoma INTERFACE)
target_sources(geoma
        INTERFACE
            FILE_SET HEADERS
            BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/include"
            FILES
                include/geoma/algorithms.h
                include/geoma/geoma.h
        PRIVATE
            # nothing

)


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


target_compile_definitions(geoma INTERFACE
        GEOMA_NAMESPACE=${GEOMA_NAMESPACE}
)


if (BUILD_TESTING)
    add_subdirectory(test)
endif ()