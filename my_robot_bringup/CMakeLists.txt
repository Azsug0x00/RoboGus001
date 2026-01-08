cmake_minimum_required(VERSION 3.8)
project(my_robot_bringup)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(ros_robot_controller_msgs REQUIRED)
find_package(xacro REQUIRED)

add_executable(cmd2motor src/cmd2motor.cpp)
ament_target_dependencies(cmd2motor rclcpp geometry_msgs ros_robot_controller_msgs)

install(
  DIRECTORY launch config worlds
  DESTINATION share/${PROJECT_NAME}/
)

install(TARGETS
  cmd2motor
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
