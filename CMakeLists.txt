cmake_minimum_required(VERSION 3.10)
project(LockIt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(CRYPTOPP_DIR ${CMAKE_SOURCE_DIR}/external/cryptopp)
include_directories(${CRYPTOPP_DIR})

set(CRYPTOPP_LIBRARY ${CRYPTOPP_DIR}/libcryptopp.a)


set(SOURCES
    src/encryptor.cpp
    src/file_handler.cpp
    src/cli_parser.cpp
)

add_library(lockit_lib ${SOURCES})
target_link_libraries(lockit_lib ${CRYPTOPP_LIBRARY})

add_executable(lockit src/main.cpp)
target_link_libraries(lockit lockit_lib)