cmake_minimum_required(VERSION 3.16)

project(RocketBallistics
    VERSION 1.0.0
    DESCRIPTION "Educational vertical-flight height calculator"
    LANGUAGES CXX
)

add_executable(rocket_ballistics main.cpp)

target_compile_features(rocket_ballistics PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(rocket_ballistics PRIVATE /W4)
else()
    target_compile_options(rocket_ballistics PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )
endif()
