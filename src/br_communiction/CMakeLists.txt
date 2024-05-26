cmake_minimum_required(VERSION 3.5)
project(br_communication)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(mav_msgs REQUIRED)

# Manually add the path to br_interfaces if needed
set(br_interfaces_DIR "${CMAKE_PREFIX_PATH}/share/br_interfaces/cmake")
find_package(br_interfaces REQUIRED)

# Include directories
include_directories(
  include
  ${rclcpp_INCLUDE_DIRS}
  ${std_msgs_INCLUDE_DIRS}
  ${geometry_msgs_INCLUDE_DIRS}
  ${mav_msgs_INCLUDE_DIRS}
  ${br_interfaces_INCLUDE_DIRS}
)

# Add executables
add_executable(${PROJECT_NAME}_node src/br_node.cpp src/cyclicTransmitter.cpp src/tcpClient.cpp)
#add_executable(${PROJECT_NAME}_server src/plcServicer.cpp src/requestTransmitter.cpp src/tcpClient.cpp)

# Specify dependencies for targets
ament_target_dependencies(${PROJECT_NAME}_node rclcpp std_msgs geometry_msgs mav_msgs br_interfaces)
#ament_target_dependencies(${PROJECT_NAME}_server rclcpp std_msgs geometry_msgs mav_msgs br_interfaces)

# Install targets
install(TARGETS
  ${PROJECT_NAME}_node
  #${PROJECT_NAME}_server
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/${PROJECT_NAME}/
  DESTINATION include/${PROJECT_NAME}
)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}/
)

ament_package()
