#include "rm_interfaces/msg/robot_state.hpp"
#include <memory>
#include <rclcpp/executors.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/utilities.hpp>

class AutoAimTestNode : public rclcpp::Node {
public:
  AutoAimTestNode() : Node("autoaim_test_node") {
    sub_ = this->create_subscription<rm_interfaces::msg::RobotState>(
        "/robot_state", 10,
        [this](const rm_interfaces::msg::RobotState::SharedPtr msg) {
          if (msg->mode == 0) {
            RCLCPP_INFO(this->get_logger(), "AUTOAIM active");
          } else {
            RCLCPP_INFO(this->get_logger(), "AUTOAIM idle, current mode=%d",
                        msg->mode);
          }
        });
  }

private:
  rclcpp::Subscription<rm_interfaces::msg::RobotState>::SharedPtr sub_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<AutoAimTestNode>());
  rclcpp::shutdown();
  return 0;
}
