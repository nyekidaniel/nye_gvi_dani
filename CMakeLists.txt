cmake_minimum_required(VERSION 3.8)
project(temperature_monitor)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

# Publisher node:
add_executable(temp_publisher src/temp_publisher.cpp)
ament_target_dependencies(temp_publisher rclcpp std_msgs)

# Subscriber node:
add_executable(temp_subscriber src/temp_subscriber.cpp)
ament_target_dependencies(temp_subscriber rclcpp std_msgs)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME})

install(TARGETS
  temp_publisher
  temp_subscriber
  DESTINATION lib/${PROJECT_NAME})



ament_package()
