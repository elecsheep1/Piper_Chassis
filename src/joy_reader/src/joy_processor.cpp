#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "joy_reader/joy_processor.hpp"
#include "Uart.hpp"  // 包含串口头文件


JoyProcessor::JoyProcessor(std::string name) : Node(name),joystick_data_{}, serial_initialized_(false)
{
    RCLCPP_INFO(this->get_logger(),"节点已启动：%s.",name.c_str());

    // 声明串口参数
    this->declare_parameter<std::string>("serial_port", "/dev/ttyS2");
    this->declare_parameter<int>("baud_rate", 115200);
    
    // 获取参数
    this->get_parameter("serial_port", serial_port_);
    this->get_parameter("baud_rate", baud_rate_);

    RCLCPP_INFO(this->get_logger(),"Serial port: %s,baud rate: %d",serial_port_.c_str(),baud_rate_);

    // 初始化串口
    setup_serial();

    // 订阅手柄话题
    joystick_subscriber_ = this->create_subscription<sensor_msgs::msg::Joy>(
        "/joy",
        1,
        std::bind(&JoyProcessor::joystick_callback,this,std::placeholders::_1)
        );
}

JoyProcessor::~JoyProcessor()
{
    // 清理资源
}

// 初始化串口
void JoyProcessor::setup_serial()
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

void JoyProcessor::joystick_callback(const sensor_msgs::msg::Joy::SharedPtr joy_msg)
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

    // D-pad (通常通过axes模拟按钮)
    if (joy_msg->axes.size() > 7)
    {
        joystick_data_.button_left = (joy_msg->axes[6] > 0.5);
        joystick_data_.button_right = (joy_msg->axes[6] < -0.5);
        joystick_data_.button_up = (joy_msg->axes[7] > 0.5);
        joystick_data_.button_down = (joy_msg->axes[7] < -0.5);
    }

    print_joystick_data();
    send_joystick_data_via_serial();
}

void JoyProcessor::send_joystick_data_via_serial()
{
    // 清空发送
    uart_->ClearWriteBuff();

    uint8_t send_buffer[8] = {0};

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

    int result = uart_->WriteBuffer(send_buffer);

    if (result > 0) {
        RCLCPP_DEBUG(this->get_logger(), "成功发送 %d 字节串口数据", result);
    } else {
        RCLCPP_WARN(this->get_logger(), "串口发送失败，返回值: %d", result);
    }        
}

void JoyProcessor::print_joystick_data()
{
    // 使用 RCLCPP_INFO_THROTTLE 限制打印频率，避免日志过多
    RCLCPP_INFO_THROTTLE(
        this->get_logger(),
        *this->get_clock(),
        500, // 每500毫秒最多打印一次
        "\n"
        "====== 手柄数据 ======\n"
        "摇杆:\n"
        "  左摇杆: X=%.2f, Y=%.2f\n"
        "  右摇杆: X=%.2f, Y=%.2f\n"
        "按钮:\n"
        "  A:%d B:%d X:%d Y:%d\n"
        "  L1:%d L2:%d R1:%d R2:%d\n"
        "方向键:\n"
        "  上:%d 下:%d 左:%d 右:%d\n"
        "======================",
        joystick_data_.axes_lx, joystick_data_.axes_ly,
        joystick_data_.axes_rx, joystick_data_.axes_ry,
        joystick_data_.button_a, joystick_data_.button_b,
        joystick_data_.button_x, joystick_data_.button_y,
        joystick_data_.button_l1, joystick_data_.button_l2,
        joystick_data_.button_r1, joystick_data_.button_r2,
        joystick_data_.button_up, joystick_data_.button_down,
        joystick_data_.button_left, joystick_data_.button_right
    );
}


int main(int argc,char** argv)
{
    rclcpp::init(argc,argv);
    auto node = std::make_shared<JoyProcessor>("joy_processor");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}