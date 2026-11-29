
find_package(deal.II REQUIRED NO_DEFAULT_PATH HINTS ${SDK_DEPS_ROOT_DIR}/dealii/lib/cmake/deal.II)
add_executable(02_example example.cpp)
target_link_libraries(02_example PRIVATE geoma dealii::dealii)