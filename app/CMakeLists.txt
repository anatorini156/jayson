add_executable(main main.c)
target_link_libraries(main PRIVATE str)
target_link_libraries(main PRIVATE arena)
target_link_libraries(main PRIVATE jayson)
