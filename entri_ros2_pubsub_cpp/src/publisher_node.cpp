#include <chrono>
#include <memory>
// TODO: Include necessary headers for rclcpp and your custom message:
// entri_ros2_pubsub_cpp/msg/robot_status.hpp
#include "entri_ros2_pubsub_cpp/msg/robot_status.hpp"
#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

class MinimalPublisher : public rclcpp::Node {
public:
  MinimalPublisher() : Node("minimal_publisher"), battery_level_(100.0) {
    // TODO: Create a publisher for entri_ros2_pubsub_cpp::msg::RobotStatus on
    // topic "robot_status" publisher_ = ...
    publisher_ =
        this->create_publisher<entri_ros2_pubsub_cpp::msg::RobotStatus>(
            "robot_status", 10);

    // TODO: Create a wall timer that triggers the timer_callback every 500ms
    // timer_ = ...
    timer_ = this->create_wall_timer(
        std::chrono::seconds(1),
        std::bind(&MinimalPublisher::timer_callback, this));
  }

private:
  void timer_callback() {
    // TODO: Create a RobotStatus message
    // auto message = ...

    // TODO: Set message fields:
    // message.robot_id = 12
    // message.battery_level = battery_level_
    // message.status_message = "Operating"

    // TODO: Print the message being published using RCLCPP_INFO
    // RCLCPP_INFO(...);

    // TODO: Publish the message
    // publisher_->publish(...);
    auto message = entri_ros2_pubsub_cpp::msg::RobotStatus();
    message.status_message = "Operating";

    if (battery_level_ < 80) {
      message.status_message = "Battery level went below 80%.";
    }

    if (battery_level_ < 0) {
      battery_level_ = 0; // Avoid going below 0
      message.status_message = "Battery drained completely.";
    }

    message.robot_id = 12;
    message.battery_level = battery_level_;

    publisher_->publish(message);
    RCLCPP_INFO(this->get_logger(),
                "Publishing status for Robot %d: %.1f%% battery. Status: %s",
                message.robot_id, message.battery_level,
                message.status_message.c_str());

    battery_level_ -= 0.5; // Simulate battery drain
  }

  // TODO: Declare the timer_ and publisher_ member variables

  double battery_level_;
  rclcpp::Publisher<entri_ros2_pubsub_cpp::msg::RobotStatus>::SharedPtr
      publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char *argv[]) {
  // TODO: Initialize rclcpp
  rclcpp::init(argc, argv);
  auto node = std::make_shared<MinimalPublisher>();

  // TODO: spin the node to keep it running
  rclcpp::spin(node);
  // rclcpp::spin(std::make_shared<MinimalPublisher>());

  // TODO: shutdown rclcpp
  rclcpp::shutdown();
  return 0;
}
