add_executable(rng-analyzer rng-analyzer.c)
target_include_directories(rng-analyzer PRIVATE ${TESTU01_INCLUDE_DIR})
target_link_libraries(rng-analyzer PRIVATE
    ${TESTU01_TESTU01_LIB}
    ${TESTU01_PROBDIST_LIB}
    ${TESTU01_MYLIB_LIB}
)
