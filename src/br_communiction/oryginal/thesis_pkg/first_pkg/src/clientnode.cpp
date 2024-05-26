#include "ros/ros.h"
#include "mav_msgs/Actuators.h"
#include "first_pkg/cyclicTransmitter.h"
#include "custom_msgs/wheels_vel.h"
#include "custom_msgs/enc_data.h"

#include <sstream>
#include <string>
#include <iostream>

std_msgs::Float64 torqueCmd[2];
std_msgs::Float64 velCmd[2];	
bool cmdTimeOut = false;
ros::Time lastCmdUpdate;

  
void cyclicCallback(const custom_msgs::wheels_vel::ConstPtr& pcdata)
{
      torqueCmd[0].data = 0;
	  torqueCmd[1].data = 0;

	  velCmd[0].data = pcdata->w_l;
	  velCmd[1].data = pcdata->w_r;
	  
	  lastCmdUpdate = ros::Time::now();
}

int main(int argc, char **argv)
{
  ros::init(argc, argv, "plc_data_exchanger");

  ros::NodeHandle n;

  ros::Publisher pub_enc = n.advertise<custom_msgs::enc_data>("encoders_data",1000);
  ros::Publisher pub_end_vel = n.advertise<custom_msgs::wheels_vel>("wheels_vel",1000);
  
  ros::Subscriber sub = n.subscribe("real_controller/cmd_wheels_vel", 1, cyclicCallback);
  ros::Rate loop_rate(100);
	
  torqueCmd[0].data = 0.0;
  torqueCmd[1].data = 0.0;
  velCmd[0].data = 0.0;
  velCmd[1].data = 0.0;
  ros::Duration cmdTimeoutDuration(1,0);	
  lastCmdUpdate = ros::Time::now();
  
  MM::CyclicTransmitter ctrans("10.0.0.2", 12010, 2);
  ctrans.connectToServer();

  
  while (ros::ok())
  {
	  ros::Duration toCheck = ros::Time::now() - lastCmdUpdate;
	  if(toCheck > cmdTimeoutDuration)
		  cmdTimeOut = true;
	  
	  if(cmdTimeOut)
	  {
		  velCmd[0].data = 0;
		  velCmd[1].data = 0;
		  torqueCmd[0].data = 0;
	      torqueCmd[1].data = 0;
		  cmdTimeOut = false;
	  }
	  
    mav_msgs::Actuators cyclicResponse = ctrans.Update(torqueCmd, velCmd, 2);
    if(cyclicResponse.angles.size()>0)
    {
      custom_msgs::enc_data msg;
	  msg.wheel_l_enc_state = cyclicResponse.angles[0];
	  msg.wheel_r_enc_state = cyclicResponse.angles[1];	  
	  msg.header.stamp = ros::Time::now();
      pub_enc.publish(msg);
	  
	  custom_msgs::wheels_vel vmsg;
	  vmsg.w_l = cyclicResponse.angular_velocities[0];
	  vmsg.w_r = cyclicResponse.angular_velocities[1];
	  vmsg.header.stamp = msg.header.stamp;
	  pub_end_vel.publish(vmsg);
    }
    ros::spinOnce();

    loop_rate.sleep();
  }

  return 0;
}
