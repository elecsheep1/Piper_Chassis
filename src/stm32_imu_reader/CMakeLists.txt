cmake_minimum_required(VERSION 3.8)
project(stm32_imu_reader)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)

# 添加串口库
add_subdirectory(external)


add_executable(imu_data_publisher 
  src/imu_data_publisher.cpp
  )

target_include_directories(imu_data_publisher PUBLIC 
  include
  external/serial/include
)

ament_target_dependencies(imu_data_publisher
  rclcpp
  std_msgs
  sensor_msgs
)

target_link_libraries(imu_data_publisher
  serial
)

install(TARGETS
  imu_data_publisher
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  include/
  DESTINATION include/${PROJECT_NAME}
)

# 导出依赖
ament_export_dependencies(
  rclcpp
  std_msgs
  sensor_msgs
)

ament_package()
