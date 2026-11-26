add_executable(lotto lotto.cpp)

target_include_directories(lotto PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(lotto PRIVATE gen)

# --gen-bbs is always available, see rng/CMakeLists.txt for why.
target_compile_definitions(lotto PRIVATE HAVE_LIBGMP)
