#include "rclcpp/rclcpp.hpp"
#include "br_interfaces/srv/get_inputs_states.hpp"
#include "br_interfaces/srv/get_wheels_status.hpp"
#include <cstdlib>

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("plc_servicer_tester");

    auto client = node->create_client<br_interfaces::srv::GetInputsState>("GetInputsState");
    auto client2 = node->create_client<br_interfaces::srv::GetWheelsStatus>("GetWheelsStatus");

    while (!client->wait_for_service(std::chrono::seconds(1))) {
        RCLCPP_INFO(node->get_logger(), "Waiting for 'GetInputsState' service to appear...");
    }

    while (!client2->wait_for_service(std::chrono::seconds(1))) {
        RCLCPP_INFO(node->get_logger(), "Waiting for 'GetWheelsStatus' service to appear...");
    }

    auto request = std::make_shared<br_interfaces::srv::GetInputsState::Request>();
    auto request2 = std::make_shared<br_interfaces::srv::GetWheelsStatus::Request>();

    auto response_future2 = client2->async_send_request(request2);
    if (rclcpp::spin_until_future_complete(node, response_future2) == rclcpp::FutureReturnCode::SUCCESS) {
        auto response2 = response_future2.get();
        RCLCPP_INFO(node->get_logger(), "Wheels status: %d", (int)response2->status);
    } else {
        RCLCPP_ERROR(node->get_logger(), "Failed to call 'GetWheelsStatus' service");
    }

    auto response_future = client->async_send_request(request);
    if (rclcpp::spin_until_future_complete(node, response_future) == rclcpp::FutureReturnCode::SUCCESS) {
        auto response = response_future.get();
        RCLCPP_INFO(node->get_logger(), "Inputs: %d", (int)response->inputs);
    } else {
        RCLCPP_ERROR(node->get_logger(), "Failed to call 'GetInputsState' service");
    }

    rclcpp::shutdown();
    return 0;
}
