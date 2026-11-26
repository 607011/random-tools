add_executable(randcam
    randcam.cpp
    disclaimer.cpp
    entropy.cpp
    Masher.cpp
)

target_include_directories(randcam PRIVATE ${CMAKE_SOURCE_DIR} ${OpenCV_INCLUDE_DIRS})
target_link_libraries(randcam PRIVATE ${OpenCV_LIBS} OpenSSL::Crypto)
