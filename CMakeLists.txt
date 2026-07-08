cmake_minimum_required(VERSION 3.30)
project(MyThreadPool CXX)

# Force C++23 so you can use modern STL features (ranges, concepts, etc.)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Just list all your .cpp files here to compile them together
add_executable(multi_thread "src/main.cpp" "src/ThreadPool.cpp")

target_include_directories( multi_thread PRIVATE include )
