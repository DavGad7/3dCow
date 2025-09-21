
cmake_minimum_required(VERSION 3.20)
project(CartoonCow LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CartoonCow
    src/main.cpp
    src/world/grass.hpp src/world/grass.cpp
    src/world/fence.hpp src/world/fence.cpp
    src/world/street_lamp.hpp src/world/street_lamp.cpp
    src/world/tree.hpp src/world/tree.cpp
    src/cow/cow.hpp src/cow/cow.cpp
)

# Try to find freeglut on the system. If you use vcpkg, supply a toolchain
# file when invoking CMake, for example:
#   cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows-static

find_package(OpenGL REQUIRED)
find_path(GLUT_INCLUDE_DIR NAMES GL/glut.h)
find_library(GLUT_LIB_RELEASE NAMES freeglut_static freeglut)
find_library(GLUT_LIB_DEBUG   NAMES freeglut_staticd freeglutd)

if(NOT GLUT_LIB_RELEASE)
    message(FATAL_ERROR "Could not find freeglut library. Install freeglut system-wide or configure vcpkg and call CMake with -DCMAKE_TOOLCHAIN_FILE=")
endif()

add_library(GLUT::GLUT UNKNOWN IMPORTED)
set_target_properties(GLUT::GLUT PROPERTIES
    IMPORTED_LOCATION_RELEASE "${GLUT_LIB_RELEASE}"
    IMPORTED_LOCATION_DEBUG   "${GLUT_LIB_DEBUG}"
    INTERFACE_INCLUDE_DIRECTORIES "${GLUT_INCLUDE_DIR}"
)

# link
target_link_libraries(CartoonCow PRIVATE OpenGL::GL GLUT::GLUT)
if(WIN32)
    target_link_libraries(CartoonCow PRIVATE gdi32 winmm)
endif()

# defs
target_compile_definitions(CartoonCow PRIVATE FREEGLUT_STATIC)
