cmake_minimum_required(VERSION 4.0)
project(aoc2025)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(common)
set(HEADER_FILES ../common/aoc.h)

find_package(Boost REQUIRED COMPONENTS program_options)
set(LIBS Boost::program_options)

file(GLOB dirs LIST_DIRECTORIES true day*)
foreach(dir ${dirs})
  get_filename_component(tgt ${dir} NAME_WE)
  add_executable(${tgt} ${dir}/${tgt}.cpp ${HEADER_FILES})
  target_link_libraries(${tgt} PRIVATE ${LIBS})
endforeach()
