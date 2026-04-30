cmake_minimum_required(VERSION 3.20)
project(lab5_threads LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab5_threads_app
    lab5_threads/lab5_threads.cpp
)

if(APPLE)
    # Help CMake/Rider find Homebrew OpenMP on macOS.
    set(OpenMP_ROOT "/opt/homebrew/opt/libomp")
endif()

find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(lab5_threads_app PRIVATE OpenMP::OpenMP_CXX)
elseif(APPLE)
    target_compile_options(lab5_threads_app PRIVATE
        -Xpreprocessor -fopenmp
        -I/opt/homebrew/opt/libomp/include
    )
    target_link_options(lab5_threads_app PRIVATE
        -L/opt/homebrew/opt/libomp/lib
        -lomp
    )
endif()
