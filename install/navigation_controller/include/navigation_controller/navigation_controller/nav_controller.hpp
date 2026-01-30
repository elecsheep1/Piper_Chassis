#ifndef __NAV_CONTROLLER_HPP
#define __NAV_CONTROLLER_HPP

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <sensor_msgs/msg/imu.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <memory>
#include <cstdint>

class Uart;

class NavController : public rclcpp::Node
{
public:
    NavController(std::string name);
    ~NavController();
private:
    struct CmdVel2ChassisSpeed_t
    {
        double linear_vel;
        double rotation_vel;
    };
    // 实例化速度结构体
    CmdVel2ChassisSpeed_t CmdVel2ChassisSpeed;

    void cmdvel_rec_callback(const geometry_msgs::msg::Twist::SharedPtr Cmd_Vel);
    // 声明订阅器
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmdvel_subscriber_;
    // 声明发布器
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr chassis_speed_publisher_;
};



#endif