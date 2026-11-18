cmake_minimum_required(VERSION 3.20)
project(Assistant_jeu_Ctrl_Team C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(assistant_jeu
    src/main.c
        src/regle.c
        include/regle.h
        src/assistant_ia.c
        include/assistant_ia.h
        include/classement.h
        src/classement.c
)

target_include_directories(assistant_jeu PRIVATE include)

enable_testing()
add_subdirectory(tests)
