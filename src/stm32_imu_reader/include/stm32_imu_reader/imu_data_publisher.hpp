#ifndef __IMU_DATA_PUBLISHER_HPP
#define __IMU_DATA_PUBLISHER_HPP

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <sensor_msgs/msg/imu.hpp>
#include <memory>
#include <cstdint>

class Uart;

class IMUDataPublisher : public rclcpp::Node
{
public:
    IMUDataPublisher(std::string name) ;
    ~IMUDataPublisher();

    typedef union __attribute__((packed)) {
    uint8_t data_uint8[48];
    float data_float[12];
    } UINT8_FLOAT_t;
private:

    // 欧拉角转四元数
    struct Quaternion
    {
        double w, x, y, z;
    };


    void timer_callback();
    void setup_serial();
    void read_serial_data();
    bool check_serial_data();
    void publish_imu_data(uint8_t* data);
    Quaternion ToQuaternion(double yaw, double pitch, double roll);
    UINT8_FLOAT_t imu_rec_data;


    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr imu_publisher_;
    int timer_ms_;

    // 串口对象
    std::unique_ptr<Uart> uart_;  //独占式智能指针，同一时间只能有一个指针指向对象
    std::string serial_port_;
    int baud_rate_;
    bool serial_initialized_;
};

#endif // STM32_SERIAL_DRIVER__SERIAL_DATA_PUBLISHER_HPP_