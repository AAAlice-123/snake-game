cmake_minimum_required(VERSION 3.16)

project(CH2CONSOLEGAME LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME}
	main.cpp
	Game.cpp
	Snake.cpp
	Food.cpp
	Renderer.cpp
	Input.cpp
	SaveSystem.cpp
)

if(MINGW)
	target_link_libraries(${PROJECT_NAME} PRIVATE winmm)
endif()
