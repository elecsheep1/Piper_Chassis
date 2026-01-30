cmake_minimum_required(VERSION 3.8)
project(navigation_controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)  # 关键：链接geometry_msgs

# 添加串口库
add_subdirectory(external)

add_executable(nav_controller 
  src/nav_controller.cpp)

target_include_directories(nav_controller PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

target_compile_features(nav_controller PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17


ament_target_dependencies(nav_controller
  "rclcpp"
  std_msgs
  sensor_msgs
  geometry_msgs
)

target_link_libraries(nav_controller
  serial
)

install(TARGETS 
  nav_controller
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY
  include/
  DESTINATION include/${PROJECT_NAME}
)

# 导出依赖
ament_export_dependencies(
  rclcpp
  std_msgs
  sensor_msgs
  geometry_msgs
)

ament_package()
