#include "first_pkg/cyclicTransmitter.h"
#include "first_pkg/float64uni.h"

mav_msgs::Actuators MM::CyclicTransmitter::Update(std_msgs::Float64* torqueCmd, std_msgs::Float64* velCmd, int cnt)
{
    mav_msgs::Actuators act;
	if(Send(torqueCmd, velCmd, cnt))
        act = Receive();
	return act;
}

bool MM::CyclicTransmitter::Send(std_msgs::Float64* torqueCmd, std_msgs::Float64* velCmd, int cnt)
{
	MM::Float64Uni fu;   		
	fu.f64.data = torqueCmd[0].data;
	for(int k=0; k < 8; k++)
    	txBuffer[k] = fu.bytes[k];
	fu.f64.data = torqueCmd[1].data;
	for(int k=0; k < 8; k++)
    	txBuffer[k+8] = fu.bytes[k];

	fu.f64.data = velCmd[0].data;
	for(int k=0; k < 8; k++)
    	txBuffer[k+16] = fu.bytes[k];
	fu.f64.data = velCmd[1].data;
	for(int k=0; k < 8; k++)
        txBuffer[k+24] = fu.bytes[k];
    return sendData();
}

mav_msgs::Actuators MM::CyclicTransmitter::Receive()
{
    mav_msgs::Actuators res;
    std_msgs::Float64 angle;
    std_msgs::Float64 vel;    
    
    if( receiveData() )
    {
 		MM::Float64Uni fu;   		
    	
        for(int i = 0; i < 2; i++)
    	{
    			for(int k=0; k < 8; k++)
    				fu.bytes[k] = rxBuffer[k+(16*i)];
    			angle.data = fu.f64.data;
    			res.angles.push_back(angle.data);
    			
    			for(int k=0; k < 8; k++)
    				fu.bytes[k] = rxBuffer[k+8+(16*i)];    			
    			vel.data = fu.f64.data;
    			res.angular_velocities.push_back(vel.data);     
 		}
    }
    return res;
}
