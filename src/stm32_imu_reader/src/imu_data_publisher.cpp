#include "stm32_imu_reader/imu_data_publisher.hpp"
#include "rclcpp/rclcpp.hpp"
#include <std_msgs/msg/string.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <chrono>
#include <cstdint>
#include "Uart.hpp"  // 包含串口头文件

IMUDataPublisher::IMUDataPublisher(std::string name) : Node(name), serial_initialized_(false) // 初始化类的成员变量
{
    RCLCPP_INFO(this->get_logger(),"节点已启动：%s.",name.c_str());
    // 声明参数
    this->declare_parameter<std::string>("serial_port","/dev/ttyUSB0");
    this->declare_parameter<int>("baud_rate",115200);
    this->declare_parameter<int>("timer_ms",1);

    // 获取参数
    this->get_parameter("serial_port",serial_port_);
    this->get_parameter("baud_rate",baud_rate_);
    this->get_parameter("timer_ms",timer_ms_);

    RCLCPP_INFO(this->get_logger(),"Serial port: %s,baud rate: %d",serial_port_.c_str(),baud_rate_);

    // 初始化串口
    setup_serial();

    // 创建发布者
    imu_publisher_ = this->create_publisher<sensor_msgs::msg::Imu>("imu_data",1);

    // 创建定时器
    timer_ = this->create_wall_timer(std::chrono::milliseconds(timer_ms_),
        std::bind(&IMUDataPublisher::timer_callback,this));

    if(serial_initialized_)
    {
        RCLCPP_INFO(this->get_logger(),"STM32 IMU Serial Driver started successfully");
    }
    else
    {
        RCLCPP_INFO(this->get_logger(),"STM32 IMU Serial Driver started in simulation mode (serial not available)");
    }
}#include "sensor_msgs/msg/joy.hpp"

IMUDataPublisher::~IMUDataPublisher()
{
  // 析构函数中不需要特殊处理，unique_ptr 会自动清理
}


// 初始化串口
void IMUDataPublisher::setup_serial()
{
    try{
        uart_ = std::make_unique<Uart>();

        int init_result = uart_->InitSerialPort(serial_port_);

        if(init_result != -1)
        {
            serial_initialized_ = true;
            RCLCPP_INFO(this->get_logger(),"Successfully opened and configured serial port(成功打开)");
        }
        else
        {
            serial_initialized_ = false;
            RCLCPP_INFO(this->get_logger(),"Failed to initialize serial port: %s (打开失败)",serial_port_.c_str());
        }
    }
    catch(const std::exception& e)
    {
        RCLCPP_INFO(this->get_logger(),"Exception when opening serial port: %s",e.what());
        serial_initialized_ = false;
    }
}

bool IMUDataPublisher::check_serial_data()
{
  if (!serial_initialized_ || !uart_) {
    return false;
  }

  // 检查串口是否仍然在线
  if (!uart_->IsSerialPortOnline()) {
    RCLCPP_ERROR(this->get_logger(), "Serial port disconnected: %s", serial_port_.c_str());
    serial_initialized_ = false;
    return false;
  }

  return true;
}

void IMUDataPublisher::read_serial_data()
{
    timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 10 * 1000;

    int select_result = uart_->Select(timeout);

    if(select_result > 0) // 说明读到了数据
    {
        int read_result = uart_->ReadBuffer();

        if(read_result > 0)
        {
            RCLCPP_INFO(this->get_logger(),"Read %d byte from serial",read_result);
            // 对齐处理
            uart_->PushreadBuffToQueue(static_cast<ssize_t>(read_result));
            // 获取数据
            uint8_t aligned_data[64];
            int8_t alignment_result = uart_->GetAlignedFromQueue(aligned_data);

            if(alignment_result == 1)
            {
                publish_imu_data(aligned_data);
            }
            else if(alignment_result == 0)
            {
                RCLCPP_DEBUG(this->get_logger(), "Incomplete data frame, waiting for more data");
            }
            else 
            {
                RCLCPP_WARN(this->get_logger(), "Data alignment failed");
            }
        }
        else if(read_result == 0)
        {
            RCLCPP_DEBUG(this->get_logger(), "No data available to read");
        }
        else
        {
            RCLCPP_ERROR(this->get_logger(), "Error reading from serial port");
        }
    }
    else if(select_result == 0)
    {
        // 超时，没有数据
        RCLCPP_DEBUG(this->get_logger(), "Serial select timeout (no data)");
    }
    else
    {
        // select 错误
        RCLCPP_ERROR(this->get_logger(), "Error in serial select");
    }
}


void IMUDataPublisher::publish_imu_data(uint8_t* data)
{
    sensor_msgs::msg::Imu imu_msg;
    // 设置时间戳和坐标系
    imu_msg.header.stamp = this->now();
    imu_msg.header.frame_id = "base_link";

    // 下面进行处理
    memcpy(&imu_rec_data.data_uint8,data + 2,36);

    float angx = (double)imu_rec_data.data_float[0];  // 滚转角 (roll)
    float angy = (double)imu_rec_data.data_float[1];  // 俯仰角 (pitch)  
    float angz = (double)imu_rec_data.data_float[2];  // 偏航角 (yaw)

    imu_msg.linear_acceleration.x = (double)imu_rec_data.data_float[6];
    imu_msg.linear_acceleration.y = (double)imu_rec_data.data_float[7];
    imu_msg.linear_acceleration.z = (double)imu_rec_data.data_float[8];

    imu_msg.angular_velocity.x = (double)imu_rec_data.data_float[3] * M_PI / 180.0;
    imu_msg.angular_velocity.y = (double)imu_rec_data.data_float[4] * M_PI / 180.0;
    imu_msg.angular_velocity.z = (double)imu_rec_data.data_float[5] * M_PI / 180.0;
    Quaternion imu_q;
    imu_q = ToQuaternion(angz * M_PI / 180.0,angy * M_PI / 180.0,angx * M_PI / 180.0);
    imu_msg.orientation.x = imu_q.x;
    imu_msg.orientation.y = imu_q.y;
    imu_msg.orientation.z = imu_q.z;
    imu_msg.orientation.w = imu_q.w;

    // 发布IMU数据
    imu_publisher_->publish(imu_msg);
    RCLCPP_DEBUG(this->get_logger(), "Published IMU data");
}

void IMUDataPublisher::timer_callback()
{
    if (check_serial_data())
    {
        read_serial_data();
    }
}

IMUDataPublisher::Quaternion IMUDataPublisher::ToQuaternion(double yaw, double pitch, double roll) // yaw (Z), pitch (Y), roll (X)
{
    // Abbreviations for the various angular functions
    double cy = cos(yaw * 0.5);
    double sy = sin(yaw * 0.5);
    double cp = cos(pitch * 0.5);
    double sp = sin(pitch * 0.5);
    double cr = cos(roll * 0.5);
    double sr = sin(roll * 0.5);
 
    Quaternion q;
    q.w = cy * cp * cr + sy * sp * sr;
    q.x = cy * cp * sr - sy * sp * cr;
    q.y = sy * cp * sr + cy * sp * cr;
    q.z = sy * cp * cr - cy * sp * sr;
 
    return q;
}

int main(int argc ,char** argv)
{
    rclcpp::init(argc,argv);
    auto node = std::make_shared<IMUDataPublisher>("serial_data_publisher");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
