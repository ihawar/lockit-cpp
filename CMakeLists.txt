include(ExternalProject)
cmake_minimum_required(VERSION 3.10)
project(LockIt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
# build and include cryptopp
set(CRYPTOPP_DIR ${CMAKE_SOURCE_DIR}/external/cryptopp)
if (WIN32)
    ExternalProject_Add(
        cryptopp_external
        SOURCE_DIR ${CRYPTOPP_DIR}
        CONFIGURE_COMMAND ""
        BUILD_COMMAND nmake /f cryptlib.mak
        INSTALL_COMMAND ""
        BUILD_IN_SOURCE 1
    )
    set(CRYPTOPP_LIBRARY ${CRYPTOPP_DIR}/cryptlib.lib)
else()
    ExternalProject_Add(
        cryptopp_external
        SOURCE_DIR ${CRYPTOPP_DIR}
        CONFIGURE_COMMAND ""
        BUILD_COMMAND make
        INSTALL_COMMAND ""
        BUILD_IN_SOURCE 1
    )
    set(CRYPTOPP_LIBRARY ${CRYPTOPP_DIR}/libcryptopp.a)
endif()

set(CRYPTOPP_LIBRARY ${CRYPTOPP_DIR}/libcryptopp.a)
include_directories(${CRYPTOPP_DIR})

# add executables
set(SOURCES
    src/encryptor.cpp
    src/file_handler.cpp
    src/cli_parser.cpp
)
# link everything
add_library(lockit_lib ${SOURCES})
target_link_libraries(lockit_lib ${CRYPTOPP_LIBRARY})

add_dependencies(lockit_lib cryptopp_external)


add_executable(lockit src/main.cpp)
target_link_libraries(lockit lockit_lib)
