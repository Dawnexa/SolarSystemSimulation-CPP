# 0. Set the minimum CMake version and declare your project
cmake_minimum_required(VERSION 3.10)
project(SolarSystemSimulation LANGUAGES C CXX)

# 1. Language standards
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD   99)          # Glad needs at least C99

# 2. Find external dependencies
find_package(glfw3 REQUIRED)

# 3. Build Glad from its single source file
set(GLAD_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/include/glad.c")

# Build a tiny static library from that single file
add_library(glad STATIC "${GLAD_SOURCE}")

# Expose the header directory (include/) to anything that links against glad
target_include_directories(glad PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

# 4. Gather your own source files
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# 5. Create your executable from your own source files
add_executable(SolarSystemSimulation ${PROJECT_SOURCES})

# 6. Link your executable against the libraries it needs
find_package(OpenGL REQUIRED)               # gives you OpenGL::GL

target_link_libraries(SolarSystemSimulation
    PRIVATE
        glfw                # from find_package(glfw3)
        glad                # our static Glad lib
        OpenGL::GL)         # system OpenGL implementation

# 7. Include directories for your own code
target_include_directories(SolarSystemSimulation
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")