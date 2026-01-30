#include <stm32_data_publisher/data_publisher.hpp>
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

// imu
#include <sensor_msgs/msg/imu.hpp>

// cmd_vel
#include <geometry_msgs/msg/twist.hpp>

// cmd
#include <std_msgs/msg/bool.hpp>

#include <cstdio>
#include <chrono>
#include <cstdint>
#include "Uart.hpp"  // 包含串口头文件

DataPublisher::DataPublisher(std::string name) : Node(name),joystick_data_{},base2odom_tf_data_{},ChassisSpeed{},serial_initialized_(false)
{
  RCLCPP_INFO(this->get_logger(),"节点已启动：%s.",name.c_str());

  // 声明串口参数
  this->declare_parameter<std::string>("serial_port", "/dev/ttyS2");
  this->declare_parameter<int>("baud_rate", 115200);
  this->declare_parameter<int>("tf_timer_ms",1);
  this->declare_parameter<int>("serial_timer_ms",10);
    
  // 获取参数
  this->get_parameter("serial_port", serial_port_);
  this->get_parameter("baud_rate", baud_rate_);
  this->get_parameter("tf_timer_ms",tf_timer_ms_);
  this->get_parameter("serial_timer_ms",serial_timer_ms_);

  RCLCPP_INFO(this->get_logger(),"Serial port: %s,baud rate: %d",serial_port_.c_str(),baud_rate_);

  // 初始化串口
  setup_serial();

  /**********TF缓冲区和监听器**********/
//   tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
//   tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

  /*************定时器*************/
  // 创建串口接收定时器
  serial_rec_timer_ = this->create_wall_timer(std::chrono::milliseconds(serial_timer_ms_),
      std::bind(&DataPublisher::serial_timer_callback,this));

  // 创建tf转换接收定时器
//   tf_read_timer_ = this->create_wall_timer(std::chrono::milliseconds(tf_timer_ms_),
//       std::bind(&DataPublisher::tf_timer_callback,this));

  /*************订阅器*************/
  // 订阅手柄话题
  joystick_subscriber_ = this->create_subscription<sensor_msgs::msg::Joy>(
    "/joy",
    1,
    std::bind(&DataPublisher::joystick_callback,this,std::placeholders::_1)
  );

  // 订阅底盘速度话题
  chassis_speed_subscriber_ = this->create_subscription<geometry_msgs::msg::Twist>(
    "/ChassisSpeed_pub",
    1,
    std::bind(&DataPublisher::ChassisSpeed_callback,this,std::placeholders::_1)
  );

  // 订阅底盘状态话题
  chassis_state_subscriber_ = this->create_subscription<std_msgs::msg::Bool>(
    "/in_arm_mode",
    1,
    std::bind(&DataPublisher::chassis_state_callback,this,std::placeholders::_1)
  );

  /*************发布者*************/
  // IMU数据发布
  imu_publisher_ = this->create_publisher<sensor_msgs::msg::Imu>("/imu_data",1);
  Speedometer_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/chassis_vel",1);

  if(serial_initialized_)
  {
    RCLCPP_INFO(this->get_logger(),"STM32 Serial Driver started successfully");
  }
  else
  {
    RCLCPP_INFO(this->get_logger(),"STM32 Serial Driver started in simulation mode (serial not available)");
  }
}

DataPublisher::~DataPublisher()
{
    // 清理资源 
}


/********************************************串口部分****************************************************/
// 串口接收回调
void DataPublisher::serial_timer_callback()
{
    if (check_serial_data())
    {
        read_serial_data();
    }
}

// 初始化串口
void DataPublisher::setup_serial()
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

bool DataPublisher::check_serial_data()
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

void DataPublisher::read_serial_data()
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
              /***********这里做数据处理************/
              publish_imu_data(aligned_data);
              /***********************************/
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



/********************************************手柄数据发送部分************************************************/
void DataPublisher::joystick_callback(const sensor_msgs::msg::Joy::SharedPtr joy_msg)
{
    // 解析摇杆数据
    joystick_data_.axes_ly = joy_msg->axes[0];
    joystick_data_.axes_lx = joy_msg->axes[1];
    joystick_data_.axes_ry = joy_msg->axes[2];
    joystick_data_.axes_rx = joy_msg->axes[3];

    // 解析按钮数据
    joystick_data_.button_a = joy_msg->buttons[0];
    joystick_data_.button_b = joy_msg->buttons[1];
    joystick_data_.button_x = joy_msg->buttons[3];
    joystick_data_.button_y = joy_msg->buttons[4];

    // 肩部按钮和扳机
    joystick_data_.button_l1 = joy_msg->buttons[6];
    joystick_data_.button_r1 = joy_msg->buttons[7];
    joystick_data_.button_l2 = joy_msg->buttons[8];
    joystick_data_.button_r2 = joy_msg->buttons[9];

    // 其他按钮
    joystick_data_.button_select = joy_msg->buttons[10];
    joystick_data_.button_start = joy_msg->buttons[11];

    // D-pad (通常通过axes模拟按钮)
    if (joy_msg->axes.size() > 7)
    {
        joystick_data_.button_left = (joy_msg->axes[6] > 0.5);
        joystick_data_.button_right = (joy_msg->axes[6] < -0.5);
        joystick_data_.button_up = (joy_msg->axes[7] > 0.5);
        joystick_data_.button_down = (joy_msg->axes[7] < -0.5);
    }
    RCLCPP_INFO(this->get_logger(), "Received joystick data: LX: %.2f, LY: %.2f, RX: %.2f, RY: %.2f, A: %d, B: %d, X: %d, Y: %d",
        joystick_data_.axes_lx, joystick_data_.axes_ly,
        joystick_data_.axes_rx, joystick_data_.axes_ry,
        joystick_data_.button_a, joystick_data_.button_b,
        joystick_data_.button_x, joystick_data_.button_y
    );
    send_joystick_data_via_serial();
}

void DataPublisher::send_joystick_data_via_serial()
{
    // 清空发送
    uart_->ClearWriteBuff();

    uint8_t send_buffer[10] = {0};

    // 帧头
    send_buffer[0] = 'j';
    send_buffer[1] = 't';

    // 摇杆数据
    send_buffer[2] = static_cast<uint8_t>((joystick_data_.axes_lx + 1) * 127);
    send_buffer[3] = static_cast<uint8_t>((joystick_data_.axes_ly + 1) * 127);
    send_buffer[4] = static_cast<uint8_t>((joystick_data_.axes_rx + 1) * 127);
    send_buffer[5] = static_cast<uint8_t>((joystick_data_.axes_ry + 1) * 127);

    // 按键数据
    send_buffer[6] = (joystick_data_.button_a << 0) |
                     (joystick_data_.button_b << 1) |
                     (joystick_data_.button_x << 2) |
                     (joystick_data_.button_y << 3) |
                     (joystick_data_.button_l1 << 4) |
                     (joystick_data_.button_r1 << 5) |
                     (joystick_data_.button_l2 << 6) |
                     (joystick_data_.button_r2 << 7);

    // 方向键数据
    send_buffer[7] = (joystick_data_.button_up << 0) |
                     (joystick_data_.button_down << 1) |
                     (joystick_data_.button_left << 2) |
                     (joystick_data_.button_right << 3); 
    
    send_buffer[8] = (arm_mode << 0) |
                     (joystick_data_.button_start << 1);

    send_buffer[9] = 'e'; // 帧尾

    int result = uart_->WriteBuffer(send_buffer);

    if (result > 0) {
        RCLCPP_DEBUG(this->get_logger(), "成功发送 %d 字节手柄数据", result);
    } else {
        RCLCPP_WARN(this->get_logger(), "手柄发送失败，返回值: %d", result);
    }        
}


/********************************************IMU数据接收部分************************************************/
void DataPublisher::publish_imu_data(uint8_t* data)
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

// 四元数转换
DataPublisher::Quaternion DataPublisher::ToQuaternion(double yaw, double pitch, double roll) // yaw (Z), pitch (Y), roll (X)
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

//  欧拉角转换
DataPublisher::EulerAngles DataPublisher::ToEulerAngles(double qx,double qy,double qz,double qw)
{
    EulerAngles euler;

    // 翻滚角 (roll, X轴)
    double sinr_cosp = 2.0 * (qw * qx + qy * qz);
    double cosr_cosp = 1.0 - 2.0 * (qx * qx + qy * qy);
    euler.roll = atan2(sinr_cosp, cosr_cosp);

    // 俯仰角 (pitch, Y轴)
    double sinp = 2.0 * (qw * qy - qz * qx);
    if (fabs(sinp) >= 1)
        euler.pitch = copysign(M_PI / 2, sinp); // 使用90度如果超出范围
    else
        euler.pitch = asin(sinp);

    // 偏航角 (yaw, Z轴)
    double siny_cosp = 2.0 * (qw * qz + qx * qy);
    double cosy_cosp = 1.0 - 2.0 * (qy * qy + qz * qz);
    euler.yaw = atan2(siny_cosp, cosy_cosp);

    return euler;
}

/********************************************Speedometer数据接收部分************************************************/
void DataPublisher::publish_Speedometer_data(uint8_t* data)
{
    geometry_msgs::msg::Twist vel_rec_msg;

    memcpy(&Speedometer_rec_data.data_uint8,data + 2 , 12);

    float Vel_x = (double)Speedometer_rec_data.data_float[0];
    float Vel_y = (double)Speedometer_rec_data.data_float[1];
    float Vel_r = (double)Speedometer_rec_data.data_float[2];

    vel_rec_msg.linear.x = Vel_x;
    vel_rec_msg.linear.y = Vel_y;
    vel_rec_msg.linear.z = 0.0;

    vel_rec_msg.angular.x = 0.0;
    vel_rec_msg.angular.y = 0.0;
    vel_rec_msg.angular.z = Vel_r;

    // 发布Speedometer数据
    Speedometer_publisher_->publish(vel_rec_msg);
    RCLCPP_DEBUG(this->get_logger(), "Published Speedometer data");
}

/********************************************TF转换获取和发送部分****************************************************/
void DataPublisher::tf_timer_callback()
{
    geometry_msgs::msg::TransformStamped transform;
    transform = tf_buffer_ ->lookupTransform(
        "odom",             // 目标坐标系
        "base_link",        // 源坐标系
        tf2::TimePointZero, // 时间戳 (0 表示最新可用)
        std::chrono::milliseconds(tf_timer_ms_)
    );

    // 提取信息
    base2odom_tf_data_.x = transform.transform.translation.x;
    base2odom_tf_data_.y = transform.transform.translation.y;
    base2odom_tf_data_.z = transform.transform.translation.z;

    base2odom_tf_data_.q.x = transform.transform.rotation.x;
    base2odom_tf_data_.q.y = transform.transform.rotation.y;
    base2odom_tf_data_.q.z = transform.transform.rotation.z;
    base2odom_tf_data_.q.w = transform.transform.rotation.w;

    base2odom_tf_data_.Euler = ToEulerAngles(base2odom_tf_data_.q.x,
                                             base2odom_tf_data_.q.y,
                                             base2odom_tf_data_.q.z,
                                             base2odom_tf_data_.q.w);

    RCLCPP_INFO(this->get_logger(),"TF Transform - Position: [%.2f, %.2f, %.2f],Yaw: [%.2f]",
        base2odom_tf_data_.x,base2odom_tf_data_.x,base2odom_tf_data_.x,base2odom_tf_data_.Euler.yaw
    );

    Send_Pose_data_via_serial();
}

void DataPublisher::Send_Pose_data_via_serial()
{
    // 清空发送
    uart_->ClearWriteBuff();

    uint8_t send_buffer[15] = {0};

    // 帧头
    send_buffer[0] = 'P';
    send_buffer[1] = 'S';

    pose_send_data.data_float[0] = base2odom_tf_data_.x;
    pose_send_data.data_float[1] = base2odom_tf_data_.y;
    pose_send_data.data_float[2] = base2odom_tf_data_.Euler.yaw;

    memcpy(&send_buffer[2],&pose_send_data.data_uint8,12);

    send_buffer[14] = 'e'; // 帧尾

    int result = uart_->WriteBuffer(send_buffer);

    if (result > 0) {
        RCLCPP_DEBUG(this->get_logger(), "成功发送 %d 字节位姿数据", result);
    } else {
        RCLCPP_WARN(this->get_logger(), "定位发送失败，返回值: %d", result);
    }
}

/********************************************底盘速度发送部分****************************************************/
// 导航速度发送
void DataPublisher::ChassisSpeed_callback(const geometry_msgs::msg::Twist::SharedPtr Cmd_Vel)
{
    ChassisSpeed.linear_vel = Cmd_Vel->linear.x;
    ChassisSpeed.rotation_vel = Cmd_Vel->angular.z;

    MATH_Limit(ChassisSpeed.linear_vel, 0.0025);
    MATH_Limit(ChassisSpeed.rotation_vel, 0.0025);

    Send_Speed_data_via_serial();
}

void DataPublisher::Send_Speed_data_via_serial()
{
    // 清空发送
    uart_->ClearWriteBuff();

    uint8_t send_buffer[11] = {0};

    // 帧头
    send_buffer[0] = 'c';
    send_buffer[1] = 's';

    Speed_send_data.data_float[0] = (float)ChassisSpeed.linear_vel;
    Speed_send_data.data_float[1] = (float)ChassisSpeed.rotation_vel;

    memcpy(&send_buffer[2],&Speed_send_data.data_uint8,8);

    send_buffer[10] = 'e'; // 帧尾

    int result = uart_->WriteBuffer(send_buffer);

    if (result > 0) {
        RCLCPP_DEBUG(this->get_logger(), "成功发送 %d 字节底盘速度数据", result);
    } else {
        RCLCPP_WARN(this->get_logger(), "底盘速度发送失败，返回值: %d", result);
    }

}

double DataPublisher::MATH_Limit(double x, double limit)
{
    return (x > limit) ? limit : ((x < -limit) ? -limit : x);
}


/********************************************底盘状态接收发送部分****************************************************/
void DataPublisher::chassis_state_callback(const std_msgs::msg::Bool::SharedPtr state_msg)
{
    arm_mode = state_msg->data ? 1 : 0;
    RCLCPP_INFO(this->get_logger(), "Chassis arm mode: %d", arm_mode);
}


int main(int argc, char ** argv)
{
  rclcpp::init(argc,argv);
  auto node = std::make_shared<DataPublisher>("data_publisher");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
