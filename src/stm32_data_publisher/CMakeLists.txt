cmake_minimum_required(VERSION 3.8)
project(stm32_data_publisher)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)

# 添加串口库
add_subdirectory(external)

add_executable(data_publisher src/data_publisher.cpp)

target_include_directories(data_publisher PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

target_compile_features(data_publisher PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17

ament_target_dependencies(data_publisher
  rclcpp
  tf2_ros
  tf2_geometry_msgs
  geometry_msgs
  std_msgs
  nav_msgs
  sensor_msgs
)

target_link_libraries(data_publisher
  serial
)

# 安装可执行文件
install(TARGETS 
  data_publisher
  DESTINATION lib/${PROJECT_NAME})

# 安装包含目录（如果有头文件）
install(DIRECTORY
  include/
  DESTINATION include/${PROJECT_NAME}
)

# 导出依赖
ament_export_dependencies(
  rclcpp
  tf2_ros
  tf2_geometry_msgs
  geometry_msgs
  std_msgs
  nav_msgs
  sensor_msgs
)

ament_package()
