#include "rclcpp/rclcpp.hpp"
#include "br_interfaces/srv/get_inputs_states.hpp"
#include "br_interfaces/srv/get_wheels_status.hpp"

#include "br_communication/requestTransmitter.hpp"

unsigned char fakeOutputs[10];
unsigned char fakeRegisters[32*8];

bool getInputs(const std::shared_ptr<br_interfaces::srv::GetInputsStates::Request> req,
               std::shared_ptr<br_interfaces::srv::GetInputsStates::Response> res)
{
    std::cout << "GetInputsStates service started" << std::endl;
    MM::RequestTransmitter rtrans("10.0.0.2", 12011, 267, 172);
    rtrans.connectToServer();
    MM::RequestResponse rcv;
    rcv = rtrans.Update(4, fakeOutputs, fakeRegisters);
    
    rtrans.disconnect();
    
    res->inputs = rcv.inputs[0];
    
    std::cout << "GetInputsStates service finished" << std::endl;
    return true;
}

bool getWheelsStatus(const std::shared_ptr<br_interfaces::srv::GetWheelsStatus::Request> req,
                     std::shared_ptr<br_interfaces::srv::GetWheelsStatus::Response> res)
{
    std::cout << "GetWheelsStatus service started" << std::endl;
    MM::RequestTransmitter rtrans("10.0.0.2", 12011, 267, 172);
    rtrans.connectToServer();
    MM::RequestResponse rcv;
    rcv = rtrans.Update(2, fakeOutputs, fakeRegisters);
    
    rtrans.disconnect();
    
    res->status = rcv.registers[0].data;
    std::cout << "GetWheelsStatus service finished" << std::endl;
    return true;
}

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("plc_servicer");

    auto service1 = node->create_service<br_interfaces::srv::GetInputsStates>(
        "GetInputsStates", &getInputs);
    auto service2 = node->create_service<br_interfaces::srv::GetWheelsStatus>(
        "GetWheelsStatus", &getWheelsStatus);
    
    RCLCPP_INFO(node->get_logger(), "PLC control services inited");
    rclcpp::spin(node);

    rclcpp::shutdown();
    return 0;
}