#include "br_communication/requestTransmitter.hpp"
#include "br_communication/float64uni.hpp"
#include <iostream>

MM::RequestResponse MM::RequestTransmitter::Update(unsigned char options, unsigned char *outputs, unsigned char *registers)
{
    MM::RequestResponse res;
    if (Send(options, outputs, registers))
        res = Receive();
    return res;
}

bool MM::RequestTransmitter::Send(unsigned char options, unsigned char *outputs, unsigned char *registers)
{   
    // options
    txBuffer[0] = options;
    
    // outputs
    for (int i = 0; i < 10; i++)
        txBuffer[i + 1] = outputs[i];
    
    // registers
    for (int k = 0; k < 32; k++)
        for (int i = 0; i < 8; i++)
            txBuffer[(k * 8) + 11 + i] = registers[(k * 8) + i];
            
    return sendData();
}

MM::RequestResponse MM::RequestTransmitter::Receive()
{
    MM::RequestResponse res;
    
    if (receiveData())
    {
        MM::Float64Uni fu;   		
        
        for (int i = 0; i < 10; i++)
        {
            res.inputs[i] = rxBuffer[i];
            // std::cout << "Received input " << i << ": " << (unsigned int)res.inputs[i] << std::endl;
        }
        
        for (int i = 0; i < 20; i++)
        {
            for (int k = 0; k < 8; k++)
                fu.bytes[k] = rxBuffer[12 + (i * 8) + k]; 
            
            res.registers[i].data = fu.f64.data;
            // std::cout << "Received register " << i << ": " << res.registers[i].data << std::endl;
        }
    }
    return res;
}
