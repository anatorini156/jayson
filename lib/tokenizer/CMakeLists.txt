add_library(tokenizer tokenizer.c)
target_include_directories(tokenizer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(tokenizer PUBLIC str)
target_link_libraries(tokenizer PUBLIC arena)
