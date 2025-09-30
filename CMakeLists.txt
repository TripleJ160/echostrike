cmake_minimum_required(VERSION 3.16)
project(EchoStrike VERSION 1.0.0 LANGUAGES CXX)

# Set C++20 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable warnings
add_compile_options(-Wall -Wextra -Wpedantic)

# Find threading library
set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
set(THREADS_PREFER_PTHREAD_FLAG TRUE)
find_package(Threads REQUIRED)

# Create executable
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Vector2D.cpp
    src/Aircraft.cpp
    src/SimulationEngine.cpp
    src/RadarPulse.cpp
    src/RadarEcho.cpp
    src/Radar.cpp
    src/Display.cpp
)

# Link threading library
target_link_libraries(${PROJECT_NAME} Threads::Threads)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE src)

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Enable testing (optional, for future use)
enable_testing()