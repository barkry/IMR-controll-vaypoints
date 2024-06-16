#include "br_communication/cyclicTransmitter.hpp"
#include "br_communication/float64uni.hpp"
#include "mav_msgs/msg/actuators.hpp"
#include "std_msgs/msg/float64.hpp"

mav_msgs::msg::Actuators MM::CyclicTransmitter::Update(std_msgs::msg::Float64* torqueCmd, std_msgs::msg::Float64* velCmd, int cnt)
{
    mav_msgs::msg::Actuators act;
    if (Send(torqueCmd, velCmd, cnt))
        act = Receive();
    return act;
}

bool MM::CyclicTransmitter::Send(std_msgs::msg::Float64* torqueCmd, std_msgs::msg::Float64* velCmd, int cnt)
{
    MM::Float64Uni fu;   		
    fu.f64.data = torqueCmd[0].data;
    for (int k = 0; k < 8; k++)
        txBuffer[k] = fu.bytes[k];
    fu.f64.data = torqueCmd[1].data;
    for (int k = 0; k < 8; k++)
        txBuffer[k + 8] = fu.bytes[k];

    fu.f64.data = velCmd[0].data;
    for (int k = 0; k < 8; k++)
        txBuffer[k + 16] = fu.bytes[k];
    fu.f64.data = velCmd[1].data;
    for (int k = 0; k < 8; k++)
        txBuffer[k + 24] = fu.bytes[k];
    return sendData();
}

mav_msgs::msg::Actuators MM::CyclicTransmitter::Receive()
{
    mav_msgs::msg::Actuators res;
    std_msgs::msg::Float64 angle;
    std_msgs::msg::Float64 vel;    
    
    if (receiveData())
    {
        MM::Float64Uni fu;   		
    	
        for (int i = 0; i < 2; i++)
        {
            for (int k = 0; k < 8; k++)
                fu.bytes[k] = rxBuffer[k + (16 * i)];
            angle.data = fu.f64.data;
            res.angles.push_back(angle.data);
    			
            for (int k = 0; k < 8; k++)
                fu.bytes[k] = rxBuffer[k + 8 + (16 * i)];
            vel.data = fu.f64.data;
            res.angular_velocities.push_back(vel.data);     
        }
    }
    return res;
}
