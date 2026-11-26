add_executable(rng-assessor
    rng-assessor.cpp
    test-entropy.cpp
    test-monte-carlo-pi.cpp
    test-bzip2.cpp
    test-frequency.cpp
    test-monobit.cpp
    test-autocorrelation.cpp
    test-serial.cpp
    test-gap.cpp
    test-maxt.cpp
    test-runs.cpp
    test-runs-fips.cpp
    test-couponcollector.cpp
    test-poker.cpp
    test-poker-fips.cpp
)

target_include_directories(rng-assessor PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(rng-assessor PRIVATE rngtest BZip2::BZip2)

if(Boost_FOUND)
    target_include_directories(rng-assessor PRIVATE ${Boost_INCLUDE_DIRS})
    target_compile_definitions(rng-assessor PRIVATE HAVE_BOOST)
endif()
