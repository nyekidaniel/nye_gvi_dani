// src/temp_publisher.cpp
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"
#include <chrono>
#include <cstdlib> // Szükséges a rand() és srand() függvényekhez

using namespace std::chrono_literals;

class TemperaturePublisher : public rclcpp::Node
{
public:
    TemperaturePublisher() : Node("temp_publisher"), count_(0)
    {
        publisher_ = this->create_publisher<std_msgs::msg::Float64>("temperature", 10);
        timer_ = this->create_wall_timer(
            1000ms, std::bind(&TemperaturePublisher::timer_callback, this));
        RCLCPP_INFO(this->get_logger(), "Temperature Publisher Node started.");
        std::srand(std::time(nullptr)); // Random generátor inicializálása
    }

private:
    void timer_callback()
    {
        auto message = std_msgs::msg::Float64();
        // Szimulált hőmérséklet generálása 20.0 és 30.0 fok között
        double temp = 20.0 + (double)(std::rand() % 1000) / 100.0;
        message.data = temp;
        RCLCPP_INFO(this->get_logger(), "Publishing: '%.2f C'", message.data);
        publisher_->publish(message);
        count_++;
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
    size_t count_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TemperaturePublisher>());
    rclcpp::shutdown();
    return 0;
}