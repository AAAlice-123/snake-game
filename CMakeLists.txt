cmake_minimum_required(VERSION 3.16)

project(CH2CONSOLEGAME LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

file(GLOB_RECURSE SRC_FILES
    "main.cpp"
    "core/*.cpp"
    "systems/*.cpp"
    "gameplay/*.cpp"
    "persistence/*.cpp"
)

add_executable(${PROJECT_NAME} ${SRC_FILES})

if(MINGW)
    target_link_libraries(${PROJECT_NAME} PRIVATE winmm)
endif()
