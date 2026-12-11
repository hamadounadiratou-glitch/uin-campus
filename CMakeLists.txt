cmake_minimum_required(VERSION 3.25)
project(uin-campus VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uincampus
    src/version.cpp
    src/tp3.cpp
)

target_include_directories(uincampus PUBLIC include)

add_executable(uin-campus-app
    app/main.cpp
)

target_link_libraries(uin-campus-app PRIVATE uincampus)

add_executable(uin-campus-tp3
    app/tp3_main.cpp
)

target_link_libraries(uin-campus-tp3 PRIVATE uincampus)
