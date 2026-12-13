cmake_minimum_required(VERSION 4.3)
project(Assignment_3_project)

set(CMAKE_CXX_STANDARD 20)

add_executable(Assignment_3_project src/main.cpp
        src/XO-Windows.cpp
        src/XO_Game.cpp
        src/Memory_Tic_Tac_Toe.cpp
        src/Memory_Tic_Tac_Toe.h
        src/Infinity_Tic_Tac_Toe.cpp
        src/Infinity_Tic_Tac_Toe.h
        src/Misere_Tic_Tac_Toe.cpp
        src/Misere_Tic_Tac_Toe.h
        src/Diamond_Tic_Tac_Toe.cpp
        src/Diamond_Tic_Tac_Toe.h)
