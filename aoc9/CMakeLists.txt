cmake_minimum_required (VERSION 3.21)

add_executable(aoc9 aoc9.cpp)
target_link_libraries(aoc9 PRIVATE fmt::fmt)

add_executable(aoc9_ aoc9_.cpp)
target_link_libraries(aoc9_ PRIVATE fmt::fmt)