#ifndef __JOY_PROCESSOR_HPP
#define __JOY_PROCESSOR_HPP

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "std_msgs/msg/header.hpp"
#include <memory>

// 前向声明 Uart 类
class Uart;

class JoyProcessor : public rclcpp::Node
{
public:
    JoyProcessor(std::string name) ;
    ~JoyProcessor();

    // 定义手柄数据结构体
    struct JoystickData_t
    {
        // 摇杆轴数据
        float axes_lx;
        float axes_ly;
        float axes_rx;
        float axes_ry;

        // 按钮
        int button_a;
        int button_b;
        int button_x;
        int button_y;

        // 肩部按钮和扳机
        int button_l1;
        int button_l2;
        int button_r1;
        int button_r2;

        // D-pad
        int button_left;
        int button_right;
        int button_up;
        int button_down;
    };
    
private:
    // 收到话题的回调函数
    void joystick_callback(const sensor_msgs::msg::Joy::SharedPtr Joy);
    // 打印手柄数据函数
    void print_joystick_data();
    // 串口发送手柄数据
    void send_joystick_data_via_serial();
    // 串口初始化
    void setup_serial();

    // 声明订阅者
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joystick_subscriber_;
    // 手柄数据
    JoystickData_t joystick_data_;

    // 串口对象
    std::unique_ptr<Uart> uart_;
    std::string serial_port_;
    int baud_rate_;
    bool serial_initialized_;
};


#endif //__JOY_PROCESSOR_H