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

set(IDIR "include/snowball")
set(NDIR "include/nwk")

add_executable(main 
  src/main.cpp src/Market.cpp src/Init.cpp src/Stock.cpp src/Utilities.cpp
  src/Project.cpp src/Player.cpp src/Project.cpp

  ${IDIR}/Init.hpp ${IDIR}/Server.hpp ${IDIR}/Market.hpp ${IDIR}/Init.hpp
  ${IDIR}/Client.hpp ${IDIR}/Shared.hpp ${IDIR}/Stock.hpp ${IDIR}/Utilities.hpp
  ${IDIR}/Player.hpp

  ${NDIR}/Client.hpp ${NDIR}/Common.hpp ${NDIR}/Connection.hpp ${NDIR}/Message.hpp
  ${NDIR}/Server.hpp
)

target_link_libraries( main LINK_PUBLIC ${Boost_LIBRARIES} )
target_include_directories(main PUBLIC include)