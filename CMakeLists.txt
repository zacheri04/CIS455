cmake_minimum_required(VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if(POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("CIS455v2")
add_compile_options(-fdeclspec)

# Add source to the test_dependencies executable.
add_executable(test_dependencies "test_dependencies.cpp")

# Add source to the rasterization executable.
add_executable(rasterization "rasterization/rasterization.cpp")

# Add source to the ray_tracing executable.
add_executable(ray_tracing "ray_tracing/ray_tracing.cpp")

# Add source to the opengl executable.
add_executable(opengl "opengl/opengl.cpp")

find_package(OpenGL REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(SDL2 CONFIG REQUIRED)

set( SDL_SHARED OFF )
set( SDL_STATIC ON )
set( GLEW_USE_STATIC_LIBS ON )
set( GLEW_STATIC true )
set( CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>" )

# Compiler Settings
# =============================================================================

# Default settings
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag(-march HAS_MARCH)
check_cxx_compiler_flag(-mtune HAS_MTUNE)
if(HAS_MARCH)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=native")
endif()
if(HAS_MTUNE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mtune=native")
endif()

# Debug settings
check_cxx_compiler_flag(-ggdb HAS_GGDB)
check_cxx_compiler_flag(-Z7 HAS_Z7)
check_cxx_compiler_flag(-ftrapv HAS_FTRAPV)
check_cxx_compiler_flag(-Od HAS_OD)
if(HAS_GGDB)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -ggdb")
elseif(HAS_Z7)
    if(MSVC)
        set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -ZI")
    else()
        set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Z7")
    endif()
endif()
if(HAS_FTRAPV)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -ftrapv")
endif()
if(HAS_OD)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Od")
endif()
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Wall")

# Release settings
check_cxx_compiler_flag(-Ob3 HAS_OB3)
check_cxx_compiler_flag(-O3 HAS_O3)
check_cxx_compiler_flag(-Ob2 HAS_OB2)
check_cxx_compiler_flag(-O2 HAS_O2)
if (HAS_OB3)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Ob3")
elseif (HAS_O3)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
elseif(HAS_OB2)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Ob2")
elseif(HAS_O2)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2")
endif()
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -DNDEBUG")

# OS settings
if (WIN32)
    add_definitions( -D_SILENCE_ALL_MS_EXT_DEPRECATION_WARNINGS )
    string(REGEX REPLACE "/MD " " " CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}")
    string(REGEX REPLACE "/MDd " " " CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -MD")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -MDd")
endif()

target_link_libraries(test_dependencies PRIVATE assimp::assimp)
target_link_libraries(test_dependencies PRIVATE GLEW::GLEW)
target_link_libraries(test_dependencies PRIVATE glfw)
target_link_libraries(test_dependencies PRIVATE glm::glm)
target_link_libraries(test_dependencies PRIVATE SDL2::SDL2main)
target_link_libraries(test_dependencies PRIVATE SDL2::SDL2)

target_link_libraries(rasterization PRIVATE assimp::assimp)
target_link_libraries(rasterization PRIVATE GLEW::GLEW)
target_link_libraries(rasterization PRIVATE glfw)
target_link_libraries(rasterization PRIVATE glm::glm)
target_link_libraries(rasterization PRIVATE SDL2::SDL2main)
target_link_libraries(rasterization PRIVATE SDL2::SDL2)

target_link_libraries(ray_tracing PRIVATE assimp::assimp)
target_link_libraries(ray_tracing PRIVATE GLEW::GLEW)
target_link_libraries(ray_tracing PRIVATE glfw)
target_link_libraries(ray_tracing PRIVATE glm::glm)
target_link_libraries(ray_tracing PRIVATE SDL2::SDL2main)
target_link_libraries(ray_tracing PRIVATE SDL2::SDL2)

target_link_libraries(opengl PRIVATE assimp::assimp)
target_link_libraries(opengl PRIVATE GLEW::GLEW)
target_link_libraries(opengl PRIVATE glfw)
target_link_libraries(opengl PRIVATE glm::glm)
target_link_libraries(opengl PRIVATE SDL2::SDL2main)
target_link_libraries(opengl PRIVATE SDL2::SDL2)
