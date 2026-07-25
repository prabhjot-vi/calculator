cmake_minimum_required(VERSION 3.30)
project(calculator)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
    "src/main.cpp"

    "src/token-type.hpp"
    "src/token-type.cpp"
    
    "src/token.hpp"
    "src/token.cpp"
)