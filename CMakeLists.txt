cmake_minimum_required(VERSION 3.15)
set(CMAKE_CXX_STANDARD 17)
project(snowball)

add_compile_options(
  -Wall
  -Werror
)

find_package( Boost 1.82 COMPONENTS program_options REQUIRED )
include_directories( ${Boost_INCLUDE_DIR} )

add_subdirectory( include )
add_subdirectory( src )

set(NDIR "include/nwk")

add_executable(main 
  src/main.cpp 

  ${NDIR}/Client.hpp ${NDIR}/Common.hpp ${NDIR}/Connection.hpp ${NDIR}/Message.hpp
  ${NDIR}/Server.hpp
)
target_link_libraries( main LINK_PUBLIC ${Boost_LIBRARIES} )
target_include_directories(main PUBLIC include)