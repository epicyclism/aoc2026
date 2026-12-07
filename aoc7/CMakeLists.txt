cmake_minimum_required (VERSION 3.21)

add_executable(aoc7_z3 aoc7_z3.cpp)
if(z3_FOUND)
    target_link_libraries(aoc7_z3 PRIVATE ctre::ctre fmt::fmt z3::libz3)
else()
    target_link_libraries(aoc7_z3 PRIVATE ctre::ctre fmt::fmt)
endif()

add_executable(aoc7 aoc7.cpp)
target_link_libraries(aoc7 PRIVATE ctre::ctre fmt::fmt)