#include "rclcpp/rclcpp.hpp"
#include "mav_msgs/msg/actuators.hpp"
#include "br_communication/cyclicTransmitter.hpp"
#include "br_interfaces/msg/wheels_velocity.hpp"
#include "br_interfaces/msg/enc_data.hpp"

#include <sstream>
#include <string>
#include <iostream>

std_msgs::msg::Float64 torqueCmd[2];
std_msgs::msg::Float64 velCmd[2];	
bool cmdTimeOut = false;
rclcpp::Time lastCmdUpdate;

void cyclicCallback(const br_interfaces::msg::WheelsVelocity::SharedPtr pcdata)
{
    torqueCmd[0].data = 0;
    torqueCmd[1].data = 0;

    velCmd[0].data = pcdata->vell;
    velCmd[1].data = pcdata->velr;
	  
    lastCmdUpdate = rclcpp::Clock().now();
}

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("plc_data_exchanger");

    auto pub_enc = node->create_publisher<br_interfaces::msg::EncData>("encoders_data", 1000);
    auto pub_end_vel = node->create_publisher<br_interfaces::msg::WheelsVelocity>("wheels_vel", 1000);
  
    auto sub = node->create_subscription<br_interfaces::msg::WheelsVelocity>(
        "real_controller/cmd_wheels_vel", 1, cyclicCallback);
    rclcpp::Rate loop_rate(100);

    torqueCmd[0].data = 0.0;
    torqueCmd[1].data = 0.0;
    velCmd[0].data = 0.0;
    velCmd[1].data = 0.0;
    rclcpp::Duration cmdTimeoutDuration(1, 0);
    lastCmdUpdate = rclcpp::Clock().now();
  
    MM::CyclicTransmitter ctrans("10.0.0.2", 12010, 2);
    ctrans.connectToServer();

    while (rclcpp::ok())
    {
        rclcpp::Duration toCheck = rclcpp::Clock().now() - lastCmdUpdate;
        if (toCheck > cmdTimeoutDuration)
            cmdTimeOut = true;

        if (cmdTimeOut)
        {
            velCmd[0].data = 0;
            velCmd[1].data = 0;
            torqueCmd[0].data = 0;
            torqueCmd[1].data = 0;
            cmdTimeOut = false;
        }

        mav_msgs::msg::Actuators cyclicResponse = ctrans.Update(torqueCmd, velCmd, 2);
        if (cyclicResponse.angles.size() > 0)
        {
            br_interfaces::msg::EncData emsg;
            emsg.lenc = cyclicResponse.angles[0];
            emsg.renc = cyclicResponse.angles[1];
            pub_enc->publish(emsg);
	  
            br_interfaces::msg::WheelsVelocity vmsg;
            vmsg.vell = cyclicResponse.angular_velocities[0];
            vmsg.velr = cyclicResponse.angular_velocities[1];
            pub_end_vel->publish(vmsg);
        }
        rclcpp::spin_some(node);

        loop_rate.sleep();
    }

    rclcpp::shutdown();
    return 0;
}