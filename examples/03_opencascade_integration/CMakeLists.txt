find_package(OpenCASCADE REQUIRED NO_DEFAULT_PATH)
add_executable(03_example example.cpp)
target_link_libraries(03_example PRIVATE geoma TKernel TKGeomBase TKBRep TKTopAlgo)

if(WIN32)
    add_custom_command(TARGET 03_example POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:03_example>
            $<TARGET_FILE_DIR:03_example>
            COMMAND_EXPAND_LISTS
            VERBATIM
    )
endif()

add_executable(03_example_incorrect_input example_incorrect_input.cpp)
target_link_libraries(03_example_incorrect_input PRIVATE geoma TKernel TKGeomBase TKBRep TKTopAlgo)

if(WIN32)
    add_custom_command(TARGET 03_example_incorrect_input POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:03_example_incorrect_input>
            $<TARGET_FILE_DIR:03_example_incorrect_input>
            COMMAND_EXPAND_LISTS
            VERBATIM
    )
endif()

add_executable(03_example_tessellation example_tessellation.cpp)
target_link_libraries(03_example_tessellation PRIVATE geoma TKernel TKGeomBase TKBRep TKTopAlgo TKMesh)
if(WIN32)
    add_custom_command(TARGET 03_example_tessellation POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:03_example_tessellation>
            $<TARGET_FILE_DIR:03_example_tessellation>
            COMMAND_EXPAND_LISTS
            VERBATIM
    )
endif()

add_executable(04_example_topology_history example_topology_history.cpp)
target_link_libraries(04_example_topology_history PRIVATE geoma TKernel TKGeomBase TKBRep TKTopAlgo TKMesh TKBool)
if(WIN32)
    add_custom_command(TARGET 04_example_topology_history POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:04_example_topology_history>
            $<TARGET_FILE_DIR:04_example_topology_history>
            COMMAND_EXPAND_LISTS
            VERBATIM
    )
endif()