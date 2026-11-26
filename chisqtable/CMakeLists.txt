add_executable(chisqtable chisqtab.cpp)
target_include_directories(chisqtable PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(chisqtable PRIVATE rngtest)
