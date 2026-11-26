add_library(gen STATIC
    bbs.cpp
    mersenne_twister.cpp
)

target_include_directories(gen PUBLIC ${CMAKE_SOURCE_DIR})

# bbs.h unconditionally includes <gmp.h>, so building this library needs GMP
# whether or not BlumBlumShub is actually selected at runtime (--gen-bbs).
find_path(GMP_INCLUDE_DIR gmp.h)
find_library(GMP_LIBRARY gmp)
if(NOT GMP_INCLUDE_DIR OR NOT GMP_LIBRARY)
    message(FATAL_ERROR "GMP (libgmp) nicht gefunden - wird fuer gen/bbs.h (Blum-Blum-Shub) benoetigt")
endif()
target_include_directories(gen PUBLIC ${GMP_INCLUDE_DIR})
target_link_libraries(gen PUBLIC ${GMP_LIBRARY})
