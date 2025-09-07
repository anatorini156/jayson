add_library(jayson jayson.c)
target_include_directories(jayson PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(jayson PUBLIC tokenizer)
