#include "navigation_controller/nav_controller.hpp"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <sensor_msgs/msg/imu.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <cstdio>
#include "Uart.hpp"  // 包含串口头文件

#define OPENLOOP

NavController::NavController(std::string name) : Node(name),CmdVel2ChassisSpeed{}
{
  RCLCPP_INFO(this->get_logger(),"节点已启动：%s.",name.c_str());
  cmdvel_subscriber_ = this->create_subscription<geometry_msgs::msg::Twist>(
    "/cmd_vel",
    1,
    std::bind(&NavController::cmdvel_rec_callback,this,std::placeholders::_1)
  );

  chassis_speed_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>(
    "/ChassisSpeed_pub",
    1
  );
}

NavController::~NavController()
{
  // 清理资源
}


void NavController::cmdvel_rec_callback(const geometry_msgs::msg::Twist::SharedPtr Cmd_Vel)
{
    // 解析CmdVel数据
    #ifdef OPENLOOP
    double linear_vel_x = Cmd_Vel->linear.x;
    double linear_vel_y = Cmd_Vel->linear.y;
    double rotation_vel_z = Cmd_Vel->angular.z;

    CmdVel2ChassisSpeed.linear_vel = linear_vel_x;
    CmdVel2ChassisSpeed.rotation_vel = rotation_vel_z;

    geometry_msgs::msg::Twist chassis_speed_msg;
    chassis_speed_msg.linear.x = CmdVel2ChassisSpeed.linear_vel;
    chassis_speed_msg.linear.y = 0.0;
    chassis_speed_msg.linear.z = 0.0;
    
    chassis_speed_msg.angular.x = 0.0;
    chassis_speed_msg.angular.y = 0.0;
    chassis_speed_msg.angular.z = CmdVel2ChassisSpeed.rotation_vel; 
    #endif

    chassis_speed_publisher_->publish(chassis_speed_msg);
    RCLCPP_INFO(this->get_logger(), "Published Chassis_Speed data");
}


int main(int argc, char ** argv)
{
  rclcpp::init(argc,argv);
  auto node = std::make_shared<NavController>("nav_controller");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
