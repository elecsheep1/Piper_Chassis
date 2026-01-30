cmake_minimum_required(VERSION 3.8)
project(joy_reader)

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

add_executable(joy_processor src/joy_processor.cpp)

target_include_directories(joy_processor PUBLIC 
  include
  external/serial/include
)

ament_target_dependencies(joy_processor 
	rclcpp
	sensor_msgs
	std_msgs
)

target_link_libraries(joy_processor
  serial
)  
	
install(TARGETS
	joy_processor
	DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  include/
  DESTINATION include/${PROJECT_NAME}
)

# 导出依赖
ament_export_dependencies(
  rclcpp
	sensor_msgs
	std_msgs
)

ament_package()
