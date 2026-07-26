cmake_minimum_required(VERSION 3.14)
project(star-fitix VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(fitix
    lib/String.cpp
    lib/Array.cpp
    lib/HashMap.cpp
    lib/Math.cpp
    lib/Memory.cpp
    lib/IO.cpp
)

target_include_directories(fitix PUBLIC inc)

option(BUILD_TESTS "Build tests" OFF)

if(BUILD_TESTS)
    enable_testing()
    set(TEST_SOURCES
        tst/test_string.cpp
        tst/test_array.cpp
        tst/test_hashmap.cpp
        tst/test_math.cpp
        tst/test_memory.cpp
        tst/test_io.cpp
    )
    foreach(TEST_SRC ${TEST_SOURCES})
        get_filename_component(TEST_NAME ${TEST_SRC} NAME_WE)
        add_executable(${TEST_NAME} ${TEST_SRC})
        target_link_libraries(${TEST_NAME} PRIVATE fitix)
        add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
    endforeach()
endif()

install(TARGETS fitix ARCHIVE DESTINATION lib)
install(DIRECTORY inc/fitix DESTINATION include)
install(FILES inc/fitix.h DESTINATION include)
