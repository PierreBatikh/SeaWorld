cmake_minimum_required(VERSION 3.20)

project(KampKoralCG LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)

if(TARGET glfw)
    set(KAMPKORAL_GLFW_TARGET glfw)
elseif(TARGET glfw3::glfw)
    set(KAMPKORAL_GLFW_TARGET glfw3::glfw)
else()
    message(FATAL_ERROR "The glfw3 package did not provide a supported CMake target.")
endif()

# CONFIGURE_DEPENDS makes CMake re-scan these directories when source files are added.
file(GLOB_RECURSE KAMPKORAL_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/include/*.cpp"
)

if(NOT KAMPKORAL_SOURCES)
    message(FATAL_ERROR "No C++ source files were found in src/ or include/.")
endif()

add_executable(KampKoral ${KAMPKORAL_SOURCES})

target_include_directories(KampKoral PRIVATE
    "${PROJECT_SOURCE_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src"
)

target_link_libraries(KampKoral PRIVATE
    ${KAMPKORAL_GLFW_TARGET}
    OpenGL::GL
    OpenGL::GLU
)

include(cmake/BuildRun.cmake)
add_build_run_targets(KampKoral "${PROJECT_SOURCE_DIR}/assets")
