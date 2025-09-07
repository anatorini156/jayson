add_library(str str.c)
target_include_directories(str PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(str PUBLIC arena)
