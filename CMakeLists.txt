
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

# freeglut via vcpkg (direct import)
if(NOT DEFINED VCPKG_INSTALLED_DIR)
    set(VCPKG_INSTALLED_DIR "${CMAKE_SOURCE_DIR}/vcpkg/installed")
endif()
if(NOT DEFINED VCPKG_TARGET_TRIPLET)
    set(VCPKG_TARGET_TRIPLET x64-windows-static)
endif()
set(_VCPKG_TRIP "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}")

find_package(OpenGL REQUIRED)
# minimal import of freeglut
find_path(GLUT_INCLUDE_DIR NAMES GL/glut.h PATHS "${_VCPKG_TRIP}/include" NO_DEFAULT_PATH REQUIRED)
find_library(GLUT_LIB_RELEASE NAMES freeglut_static freeglut PATHS "${_VCPKG_TRIP}/lib" NO_DEFAULT_PATH)
find_library(GLUT_LIB_DEBUG   NAMES freeglut_staticd freeglutd PATHS "${_VCPKG_TRIP}/debug/lib" "${_VCPKG_TRIP}/lib" NO_DEFAULT_PATH)
if(NOT GLUT_LIB_RELEASE)
    message(FATAL_ERROR "Could not find freeglut release library in ${_VCPKG_TRIP}/lib")
endif()
add_library(GLUT::GLUT UNKNOWN IMPORTED)
set_target_properties(GLUT::GLUT PROPERTIES
    IMPORTED_LOCATION_RELEASE "${GLUT_LIB_RELEASE}"
    IMPORTED_LOCATION_DEBUG   "${GLUT_LIB_DEBUG}"
    INTERFACE_INCLUDE_DIRECTORIES "${GLUT_INCLUDE_DIR}"
)
set_target_properties(GLUT::GLUT PROPERTIES
    IMPORTED_LOCATION_MINSIZEREL "${GLUT_LIB_RELEASE}"
    IMPORTED_LOCATION_RELWITHDEBINFO "${GLUT_LIB_RELEASE}"
)

# link
target_link_libraries(CartoonCow PRIVATE OpenGL::GL GLUT::GLUT)
if(WIN32)
    target_link_libraries(CartoonCow PRIVATE gdi32 winmm)
endif()

# defs
target_compile_definitions(CartoonCow PRIVATE FREEGLUT_STATIC)
