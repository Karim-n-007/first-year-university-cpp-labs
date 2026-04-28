cmake_minimum_required(VERSION 3.5.0)
project(evm)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(WxWidgets REQUIRED)

include(FetchContent)
FetchContent_Declare(cpr GIT_REPOSITORY https://github.com/libcpr/cpr.git)
FetchContent_MakeAvailable(cpr)


FetchContent_Declare(json GIT_REPOSITORY https://github.com/nlohmann/json.git)
FetchContent_MakeAvailable(json)



add_executable(${PROJECT_NAME} main.cpp
        cache.h
        cache.cpp
        Requests.cpp
        Requests.h
        ArgParser.cpp
        ArgParser.h
        Labwork.cpp
        Labwork.h
        GUI.h
        GUI.cpp

)

add_subdirectory(
    wxWidgets
)

target_link_libraries(evm PRIVATE 
    nlohmann_json
    cpr::cpr
    wx::core
    wx::base
)






target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR})
