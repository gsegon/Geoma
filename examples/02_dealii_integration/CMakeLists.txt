find_package(deal.II REQUIRED NO_DEFAULT_PATH)
add_executable(02_example example.cpp)
target_link_libraries(02_example PRIVATE geoma dealii::dealii)