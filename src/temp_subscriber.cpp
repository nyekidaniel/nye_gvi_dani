// src/temp_subscriber.cpp
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

using std::placeholders::_1;

class TemperatureSubscriber : public rclcpp::Node
{
public:
    TemperatureSubscriber() : Node("temp_subscriber")
    {
        subscription_ = this->create_subscription<std_msgs::msg::Float64>(
            "temperature", 10, std::bind(&TemperatureSubscriber::topic_callback, this, _1));
        RCLCPP_INFO(this->get_logger(), "Temperature Subscriber Node started. Alert at > 28.0 C");
    }

private:
    void topic_callback(const std_msgs::msg::Float64::SharedPtr msg) const
    {
        double current_temp = msg->data;
        RCLCPP_INFO(this->get_logger(), "Received: '%.2f C'", current_temp);

        if (current_temp > 28.0) {
            RCLCPP_WARN(this->get_logger(), "!!! HIGH TEMPERATURE ALERT: %.2f C !!!", current_temp);
        }
    }

    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TemperatureSubscriber>());
    rclcpp::shutdown();
    return 0;
}