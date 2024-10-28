cmake_minimum_required(VERSION 3.20)
project(snowball VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler options
add_compile_options(-Wall -Werror)

# Find Boost
find_package(Boost 1.82 COMPONENTS program_options REQUIRED)
if(NOT Boost_FOUND)
    message(FATAL_ERROR "Boost not found")
endif()

# Find Protobuf
find_package(Protobuf REQUIRED)
if(NOT Protobuf_FOUND)
    message(FATAL_ERROR "Protobuf not found")
endif()
include_directories(${Protobuf_INCLUDE_DIRS})

# Find Abseil
find_package(absl REQUIRED)

# Specify the directory containing .proto files
set(PROTO_DIR "${CMAKE_CURRENT_SOURCE_DIR}/proto")

# Collect all .proto files
file(GLOB PROTO_FILES "${PROTO_DIR}/*.proto")

# Generate C++ source and header files from .proto
protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTO_FILES})

# Include the generated Protobuf headers
include_directories(${CMAKE_CURRENT_BINARY_DIR})

# Automatically collect all .cpp files in the ./user directory
file(GLOB USER_CPP_FILES "${CMAKE_CURRENT_SOURCE_DIR}/user/*.cpp")

# Automatically collect all .hpp files in the ./user directory
file(GLOB USER_HPP_FILES "${CMAKE_CURRENT_SOURCE_DIR}/user/*.hpp")

file(GLOB_RECURSE USER_CPP_FILES_REC "${CMAKE_CURRENT_SOURCE_DIR}/user/**/*.cpp")
file(GLOB_RECURSE USER_HPP_FILES_REC "${CMAKE_CURRENT_SOURCE_DIR}/user/**/*.hpp")


# Define source and header files
set(SOURCE_FILES 
  src/main.cpp 
  src/Manager.cpp 
  src/Init.cpp 
  src/Utilities.cpp
  src/Project.cpp 
  src/Server.cpp
  src/Client.cpp

  ${USER_CPP_FILES}          # Automatically added .cpp files
  ${USER_CPP_FILES_REC}      # Automatically added .cpp files
  ${PROTO_SRCS}
)

set(HEADER_FILES
  include/snowball/Init.hpp 
  include/snowball/Server.hpp 
  include/snowball/Manager.hpp 
  include/snowball/Client.hpp 
  include/snowball/Shared.hpp 
  include/snowball/Utilities.hpp
  include/snowball/TaskHandler.hpp
  include/snowball/TaskHandlerT.hpp
  include/nwk/Client.hpp 
  include/nwk/Common.hpp 
  include/nwk/Connection.hpp 
  include/nwk/Message.hpp
  include/nwk/Server.hpp

  ${USER_HPP_FILES}          # Automatically added .hpp files
  ${USER_HPP_FILES_REC}      # Automatically added .hpp files
  ${PROTO_HDRS}
)

# Add executable
add_executable(main 
  ${SOURCE_FILES} 
)

# Link libraries
target_link_libraries(main 
  PRIVATE 
    Boost::program_options 
    protobuf::libprotobuf
    absl::log_internal_message
    absl::log_internal_check_op
)

# Include directories for the target
target_include_directories(main 
  PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/user
    ${CMAKE_CURRENT_BINARY_DIR}
    ${Boost_INCLUDE_DIRS}
    ${Protobuf_INCLUDE_DIRS}
)
