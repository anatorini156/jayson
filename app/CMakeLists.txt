add_executable(main main.c)
target_link_libraries(main PRIVATE jayson)
target_link_libraries(main PRIVATE arena)
