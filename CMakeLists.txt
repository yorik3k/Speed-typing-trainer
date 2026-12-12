cmake_minimum_required(VERSION 3.16)
project(TypingTrainer LANGUAGES CXX)          # ← project() первым

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

set(CORE_SOURCES core/model.cpp core/keyboard.cpp core/analyzer.cpp
                 core/generator.cpp core/storage.cpp)
set(UI_SOURCES   ui/mainwindow.cpp ui/trainingview.cpp ui/heatmap.cpp)

add_library(trainer_core STATIC ${CORE_SOURCES})
target_include_directories(trainer_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(trainer_core PUBLIC Qt6::Core)

add_executable(typing-trainer main.cpp ${UI_SOURCES})
target_link_libraries(typing-trainer PRIVATE trainer_core Qt6::Widgets Qt6::Charts)

enable_testing()                               # ← после project(), до add_test
add_executable(test_core test_core.cpp)
target_link_libraries(test_core PRIVATE trainer_core)
add_test(NAME core_tests COMMAND test_core)
