#include "rclcpp/rclcpp.hpp"
#include "br_communication/srv/GetInputsState.hpp"
#include "br_communication/srv/GetWheelsStatus.hpp"

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("plc_servicer_tester");

  auto client = node->create_client<br_communication::srv::GetInputsState>("GetInputsState");
  auto client2 = node->create_client<br_communication::srv::GetWheelsStatus>("GetWheelsStatus");

  auto request = std::make_shared<br_communication::srv::GetInputsState::Request>();
  auto request2 = std::make_shared<br_communication::srv::GetWheelsStatus::Request>();

  while (!client->wait_for_service(std::chrono::seconds(1))) {
    if (!rclcpp::ok()) {
      RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Interrupted while waiting for the service. Exiting.");
      return 0;
    }
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Waiting for service to appear...");
  }

  while (!client2->wait_for_service(std::chrono::seconds(1))) {
    if (!rclcpp::ok()) {
      RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Interrupted while waiting for the service. Exiting.");
      return 0;
    }
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Waiting for service to appear...");
  }

  auto future_result = client->async_send_request(request);
  auto future_result2 = client2->async_send_request(request2);

  if (rclcpp::spin_until_future_complete(node, future_result2) == rclcpp::FutureReturnCode::SUCCESS) {
    RCLCPP_INFO(node->get_logger(), "Wheels status: %d", static_cast<int>(future_result2.get()->status));
  } else {
    RCLCPP_ERROR(node->get_logger(), "Failed to call 'GetWheelsStatus' service");
  }

  if (rclcpp::spin_until_future_complete(node, future_result) == rclcpp::FutureReturnCode::SUCCESS) {
    RCLCPP_INFO(node->get_logger(), "Inputs: %d", static_cast<int>(future_result.get()->inputs));
  } else {
    RCLCPP_ERROR(node->get_logger(), "Failed to call 'GetInputsState' service");
  }

  rclcpp::shutdown();
  return 0;
}