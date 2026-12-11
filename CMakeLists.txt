cmake_minimum_required(VERSION 3.20)
project(uin-campus CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(uin-campus-core
  src/version.cpp
  src/regles.cpp
  src/saisie.cpp
  src/calculs.cpp
  src/tp3.cpp
  src/tp4.cpp
)
target_include_directories(uin-campus-core PUBLIC include)

add_executable(uin-campus-tp3 app/tp3_main.cpp)
target_link_libraries(uin-campus-tp3 PRIVATE uin-campus-core)
add_executable(uin-campus-tp4 app/tp4_main.cpp)
target_link_libraries(uin-campus-tp4 PRIVATE uin-campus-core)
add_executable(uin-campus app/main.cpp)
target_link_libraries(uin-campus PRIVATE uin-campus-core)
