cmake_minimum_required(VERSION 3.20)
project(ros2_cpp_practice)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  find_package(geometry_msgs)
  find_package(turtlesim_msgs)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()


#add_executable(HelloTurtleNode src/Hello_Node.cpp)
#ament_target_dependencies(HelloTurtleNode rclcpp geometry_msgs turtlesim_msgs)

#install(TARGETS HelloTurtleNode DESTINATION lib/${PROJECT_NAME})


add_executable(HelloTurtleNode src/ReminderPractice.cpp)
ament_target_dependencies(HelloTurtleNode rclcpp geometry_msgs turtlesim_msgs)

install(TARGETS HelloTurtleNode DESTINATION lib/${PROJECT_NAME})

ament_package()
