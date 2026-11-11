cmake_minimum_required(VERSION 3.20)

project(PC1T_Hra_Lode CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automaticky vyhledá všechny .cpp i .hpp soubory ve složce src
file(GLOB_RECURSE ZDROJAKY 
    "src/*.cpp"
    "src/*.hpp"
    "src/*.h"
)

# Sestaví projekt ze všech nalezených souborù
add_executable(lode ${ZDROJAKY})