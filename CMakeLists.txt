cmake_minimum_required(VERSION 3.10)
project(linux_sim)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(linux_sim
    main.cpp
    Shell.cpp
    command.cpp
    FileSystem.cpp
)

target_include_directories(linux_sim PRIVATE .)
