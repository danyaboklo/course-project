cmake_minimum_required(VERSION 3.15)

project(course_project)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab7
    main.cpp
    src/DnaSequence.cpp
    src/BaseDnaComponent.cpp
    src/Gene.cpp
    src/Promoter.cpp
    src/Terminator.cpp
    src/GeneticConstruction.cpp
    src/SimulationModes.cpp
    src/SequenceLength.cpp
    src/ComponentRegistry.cpp
    src/AnalysisResult.cpp
    src/SummaryFormatter.cpp
    src/CollectionsDemo.cpp
)

target_include_directories(lab7 PRIVATE include)
