#include "rclcpp/rclcpp.hpp"
#include "mav_msgs/msg/actuators.hpp"
#include "br_communication/cyclicTransmitter.hpp"
#include "br_interfaces/msg/cmd_wheel_control.hpp"
#include "br_interfaces/msg/enc_data.hpp"
#include "br_interfaces/msg/wheels_velocity.hpp"

#include <sstream>
#include <string>
#include <iostream>

std_msgs::msg::Float64 torqueCmd[2];
std_msgs::msg::Float64 velCmd[2];	
bool cmdTimeOut = false;
rclcpp::Time lastCmdUpdate;
std::shared_ptr<rclcpp::Node> node;

void cyclicCallback(const br_interfaces::msg::WheelsVelocity::SharedPtr pcdata)
{
      torqueCmd[0].data = 0.0;
      torqueCmd[1].data = 0.0;

      velCmd[0].data = pcdata->w_l;
      velCmd[1].data = pcdata->w_r;
      std::cout<<velCmd[0].data<<std::endl;

      lastCmdUpdate = node->now();
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  node = rclcpp::Node::make_shared("plc_data_exchanger");

  auto pub_enc = node->create_publisher<br_interfaces::msg::EncData>("encoders_data", 10);
  auto pub_end_vel = node->create_publisher<br_interfaces::msg::WheelsVelocity>("wheels_vel", 10);
  
  auto sub = node->create_subscription<br_interfaces::msg::WheelsVelocity>(
    "real_controller/cmd_wheels_vel", 1, cyclicCallback);
  rclcpp::Rate loop_rate(100);
	
  torqueCmd[0].data = 0.0;
  torqueCmd[1].data = 0.0;
  velCmd[0].data = 0.0;
  velCmd[1].data = 0.0;
  rclcpp::Duration cmdTimeoutDuration(1,0);	
  lastCmdUpdate = node->now();
  
  MM::CyclicTransmitter ctrans("10.0.0.2", 12010, 2);
  ctrans.connectToServer();

  while (rclcpp::ok())
  {
      rclcpp::Duration toCheck = node->now() - lastCmdUpdate;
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
          br_interfaces::msg::EncData msg;
          msg.wheel_l_enc_state = cyclicResponse.angles[0];
          msg.wheel_r_enc_state = cyclicResponse.angles[1];
          pub_enc->publish(msg);
          
          br_interfaces::msg::WheelsVelocity vmsg;
          vmsg.w_l = cyclicResponse.angular_velocities[0];
          vmsg.w_r = cyclicResponse.angular_velocities[1];
          pub_end_vel->publish(vmsg);
      }
      rclcpp::spin_some(node);

      loop_rate.sleep();
  }

  rclcpp::shutdown();
  return 0;
}
