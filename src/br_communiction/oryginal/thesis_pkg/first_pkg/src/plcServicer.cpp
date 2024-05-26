#include "ros/ros.h"
#include "first_pkg/GetInputsState.h"
#include "first_pkg/GetWheelsStatus.h"
#include "first_pkg/requestTransmitter.h"

unsigned char fakeOutputs[10];
unsigned char fakeRegisters[32*8];

bool getInputs(first_pkg::GetInputsState::Request  &req,
         first_pkg::GetInputsState::Response &res)
{
	std::cout << "GetInputsState service started" << std::endl;
	MM::RequestTransmitter rtrans("10.0.0.2", 12011, 267, 172);
	rtrans.connectToServer();
	MM::RequestResponse rcv;
	rcv = rtrans.Update(4, fakeOutputs, fakeRegisters);
	
	rtrans.disconnect();
	
	res.inputs = rcv.inputs[0];
	
	std::cout << "GetInputsState service finished" << std::endl;
	return true;
}

bool getWheelsStatus(first_pkg::GetWheelsStatus::Request  &req,
         first_pkg::GetWheelsStatus::Response &res)
{
	std::cout << "GetWheelsStatus service started" << std::endl;
	MM::RequestTransmitter rtrans("10.0.0.2", 12011, 267, 172);
	rtrans.connectToServer();
	MM::RequestResponse rcv;
	rcv = rtrans.Update(2, fakeOutputs, fakeRegisters);
	
	rtrans.disconnect();
	
	res.status = rcv.registers[0].data;
	//std::cout << "wynik: " << rcv.registers[0].data << std::endl;
	std::cout << "GetWheelsStatus service finished" << std::endl;
	return true;
}

int main(int argc, char **argv)
{
  ros::init(argc, argv, "plc_servicer");
  ros::NodeHandle n;

  ros::ServiceServer service1 = n.advertiseService("GetInputsState", getInputs);
  ros::ServiceServer service2 = n.advertiseService("GetWheelsStatus", getWheelsStatus);
  
  ROS_INFO("PLC control services inited");
  ros::spin();

  return 0;
}