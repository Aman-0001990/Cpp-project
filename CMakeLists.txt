cmake_minimum_required(VERSION 3.10)
project(RoutePlanner)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(route_planner 
    src/main.cpp
    src/route_planner.cpp
    src/route_planner.h
    src/model.cpp
    src/model.h
)

# Include directories
target_include_directories(route_planner PRIVATE ${PROJECT_SOURCE_DIR}/include)

# Add external dependencies (if any)
# find_package(Boost REQUIRED COMPONENTS filesystem system)
# target_link_libraries(route_planner PRIVATE Boost::filesystem Boost::system)
