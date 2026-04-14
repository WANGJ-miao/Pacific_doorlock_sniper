#include "rm_interfaces/msg/robot_state.hpp"
#include <cstdint>
#include <memory>
#include <rclcpp/executors.hpp>
#include <rclcpp/logging.hpp>
#include <rclcpp/node.hpp>
#include <rclcpp/publisher.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/timer.hpp>
#include <rclcpp/utilities.hpp>
#include <rm_interfaces/msg/robot_state.hpp>

class SerialManagerNode : public rclcpp::Node {
	public:
		SerialManagerNode() : Node("serial_manager_node")
	{
		pub_ = this->create_publisher<rm_interfaces::msg::RobotState>("/robot_state", 10);

		timer_ = this->create_wall_timer(std::chrono::milliseconds(500), 
				[this]() {
				rm_interfaces::msg::RobotState msg;
				msg.mode = current_node_;
				msg.bullet_speed = 15.0;
				msg.yaw = 1.23;
				msg.pitch = 0.45;
				msg.enemy_color = 0;

				pub_->publish(msg);
				RCLCPP_INFO(this->get_logger(), "publish mode=%d", msg.mode);

				current_node_ = (current_node_ == 0) ? 1 : 0;
				});

	}	
		private:
		uint8_t current_node_ = 0;
		rclcpp::Publisher<rm_interfaces::msg::RobotState>::SharedPtr pub_;
		rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv) {
	rclcpp::init(argc, argv);
	rclcpp::spin(std::make_shared<SerialManagerNode>());
	rclcpp::shutdown();
	return 0;
}
