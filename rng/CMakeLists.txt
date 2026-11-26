add_executable(rng rng.cpp)

target_include_directories(rng PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(rng PRIVATE gen)

if(Boost_FOUND)
    target_include_directories(rng PRIVATE ${Boost_INCLUDE_DIRS})
    target_compile_definitions(rng PRIVATE HAVE_BOOST)
endif()

find_package(OpenSSL QUIET)
if(OpenSSL_FOUND)
    target_link_libraries(rng PRIVATE OpenSSL::Crypto)
    target_compile_definitions(rng PRIVATE HAVE_LIBSSL)
endif()

# --gen-bbs is always available since gen/bbs.h (and thus libgmp) is a hard
# dependency of the gen library; the original HAVE_LIBGMP feature switch
# (optional GMP) is therefore unconditionally on here.
target_compile_definitions(rng PRIVATE HAVE_LIBGMP)

# VIA PadLock (HAVE_PADLOCK) and the historic Windows-only code paths
# (CryptGenRandom, a TPM path reachable only via _WIN32/_MSC_VER) are not
# wired up: this project targets Linux/macOS only, see README.
