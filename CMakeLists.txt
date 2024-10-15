cmake_minimum_required(VERSION 3.15)
project(snowball VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler options
add_compile_options(-Wall -Werror)

# Find Boost
find_package(Boost 1.82 COMPONENTS program_options REQUIRED)
if(NOT Boost_FOUND)
    message(FATAL_ERROR "Boost not found")
endif()
include_directories(${Boost_INCLUDE_DIRS})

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

# Add subdirectories
#add_subdirectory(include)
#add_subdirectory(src)
#add_subdirectory(user)

# Include the generated Protobuf headers
include_directories(${CMAKE_CURRENT_BINARY_DIR})

# Define source and header files
set(SOURCE_FILES 
  src/main.cpp 
  src/Manager.cpp 
  src/Init.cpp 
  src/Utilities.cpp
  src/Project.cpp 
  src/Server.cpp

  user/TaskRegistry.cpp
  user/MainFunction.cpp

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
  include/nwk/Client.hpp 
  include/nwk/Common.hpp 
  include/nwk/Connection.hpp 
  include/nwk/Message.hpp
  include/nwk/Server.hpp

  user/ExampleHandler.hpp
  user/MainFunction.hpp

  ${PROTO_HDRS}
)

# Add executable
add_executable(main 
  ${SOURCE_FILES} 
  # ${HEADER_FILES}
)

# Link libraries
target_link_libraries(main 
  PRIVATE Boost::program_options 
  PRIVATE protobuf::libprotobuf
  absl::log_internal_message
  absl::log_internal_check_op
)

# Include directories for the target
target_include_directories(main 
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/user
  PUBLIC ${CMAKE_CURRENT_BINARY_DIR}
)
