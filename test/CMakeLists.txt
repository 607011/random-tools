add_library(rngtest STATIC
    chisq.cpp
    popcount.cpp
)
target_include_directories(rngtest PUBLIC ${CMAKE_SOURCE_DIR})
