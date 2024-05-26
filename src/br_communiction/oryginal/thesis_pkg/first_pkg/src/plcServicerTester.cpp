#include "ros/ros.h"
#include "first_pkg/GetInputsState.h"
#include "first_pkg/GetWheelsStatus.h"
#include <cstdlib>

int main(int argc, char **argv)
{
  ros::init(argc, argv, "plc_servicer_tester");

  ros::NodeHandle n;
  
  ros::ServiceClient client = n.serviceClient<first_pkg::GetInputsState>("GetInputsState");
  first_pkg::GetInputsState srv;
 
 ros::ServiceClient client2 = n.serviceClient<first_pkg::GetWheelsStatus>("GetWheelsStatus");
  first_pkg::GetWheelsStatus srv2;

  if (client2.call(srv2))
      ROS_INFO("Wheels status: %d", (int)srv2.response.status);
  else
      ROS_ERROR("Failed to call 'GetWheelsStatus' service");
/*
if (client2.call(srv2))
      ROS_INFO("Wheels status: %d", (int)srv2.response.status);
  else
      ROS_ERROR("Failed to call 'GetWheelsStatus' service");
*/

  if (client.call(srv))
      ROS_INFO("Inputs: %d", (int)srv.response.inputs );
  else
      ROS_ERROR("Failed to call 'GetInputsState' service");
/*
  if (client.call(srv))
      ROS_INFO("Inputs: %d", (int)srv.response.inputs );
  else
      ROS_ERROR("Failed to call 'GetInputsState' service");
  */
 
  return 0;
}