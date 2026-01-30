#ifndef __DATA_PUBLISHER_HPP
#define __DATA_PUBLISHER_HPP

#include "rclcpp/rclcpp.hpp"
// tf
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
// joy
#include "sensor_msgs/msg/joy.hpp"
#include "std_msgs/msg/header.hpp"
// imu
#include <sensor_msgs/msg/imu.hpp>
// cmd_vel
#include <geometry_msgs/msg/twist.hpp>
// cmd
#include <std_msgs/msg/bool.hpp>

#include <chrono>
#include <memory>
#include <string>

class Uart;

class DataPublisher : public rclcpp::Node
{
public:
    DataPublisher(std::string name);
    ~DataPublisher();

    /*消息接收数据转换联合体*/
    typedef union __attribute__((packed)) {
    uint8_t data_uint8[48];
    float data_float[12];
    } UINT8_FLOAT_t;
private:
    /*手柄接收*/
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

        // 其他按钮
        int button_select;
        int button_start;
    };
    // 收到话题的回调函数
    void joystick_callback(const sensor_msgs::msg::Joy::SharedPtr Joy);
    // 串口发送手柄数据
    void send_joystick_data_via_serial();
    // 声明订阅者
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joystick_subscriber_;
    // 手柄数据
    JoystickData_t joystick_data_;

    /*TF转换数据接收和发送*/
    // 定义位姿数据结构体
    struct Quaternion
    {
        double w, x, y, z;
    };
    struct EulerAngles
    {
        double roll,pitch,yaw;
    };
    struct PoseData_t
    {
        double x;
        double y;
        double z;

        Quaternion q;

        EulerAngles Euler;
    };
    // 定时器中断回调函数
    void tf_timer_callback();
    void Send_Pose_data_via_serial();
    // 声明TF缓冲区和监听器
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    // 声明定时器
    rclcpp::TimerBase::SharedPtr tf_read_timer_;
    PoseData_t base2odom_tf_data_;
    UINT8_FLOAT_t pose_send_data;
    int tf_timer_ms_;

    /*底盘速度数据接收和发送*/
    // 定义底盘速度数据结构体
    struct ChassisSpeed_t
    {
        double linear_vel;
        double rotation_vel;
    };
    // 接收中断回调函数
    void ChassisSpeed_callback(const geometry_msgs::msg::Twist::SharedPtr Cmd_Vel);
    void ChassisSpeed_timer_callback();
    void Send_Speed_data_via_serial();
    // 声明速度消息订阅器
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr chassis_speed_subscriber_;
    // 声明定时器
    rclcpp::TimerBase::SharedPtr chassis_speed_timer_;
    ChassisSpeed_t ChassisSpeed;
    UINT8_FLOAT_t Speed_send_data;


    /*IMU数据收发*/
    void publish_imu_data(uint8_t* data);
    UINT8_FLOAT_t imu_rec_data;
    rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr imu_publisher_;
    int serial_timer_ms_;

    /*Speedometer数据收发*/
    void publish_Speedometer_data(uint8_t* data);
    UINT8_FLOAT_t Speedometer_rec_data;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr Speedometer_publisher_;

    /*底盘状态标志位接收和发送*/
    enum ChassisStateEnum
    {
        MASTER_IDLE,
        MASTER_REMOTE,
		MASTER_NAV,
		MASTER_PIPER,
    };

    struct ChassisState_t
    {
        ChassisStateEnum ChassisState;
    };
    
    void chassis_state_callback(const std_msgs::msg::Bool::SharedPtr state_msg);
    // 声明状态消息订阅器
    rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr chassis_state_subscriber_;
    ChassisState_t chassis_state = {MASTER_IDLE};
    bool last_state_ = false;
    bool state_initialized_ = false;
    int arm_mode = 0;

    /*串口部分*/
    // 串口初始化
    void setup_serial();
    void read_serial_data();
    bool check_serial_data();
    void serial_timer_callback();
    // 串口对象
    rclcpp::TimerBase::SharedPtr serial_rec_timer_;
    std::unique_ptr<Uart> uart_;
    std::string serial_port_;
    int baud_rate_;
    bool serial_initialized_;

    // MATH
    // 欧拉角转四元数
    Quaternion ToQuaternion(double yaw, double pitch, double roll);
    // 四元数转欧拉角
    EulerAngles ToEulerAngles(double qx,double qy,double qz,double qw);
    // 限幅
    double MATH_Limit(double x, double limit);
};

#endif 