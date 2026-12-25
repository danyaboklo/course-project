cmake_minimum_required(VERSION 3.15)

project(course_project)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab5
    main.cpp
    src/DnaSequence.cpp
    src/BaseDnaComponent.cpp
    src/Gene.cpp
    src/Promoter.cpp
    src/Terminator.cpp
    src/GeneticConstruction.cpp
    src/SimulationModes.cpp
)

target_include_directories(lab5 PRIVATE include)
