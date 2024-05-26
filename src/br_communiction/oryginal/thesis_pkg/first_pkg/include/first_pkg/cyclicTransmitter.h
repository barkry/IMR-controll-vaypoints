#include "std_msgs/Float64.h"
#include "mav_msgs/Actuators.h"
#include "tcpClient.h"
#include <vector>

namespace MM
{
    class CyclicTransmitter : public TCPclient
    {
        public:
            CyclicTransmitter(std::string server_address, int server_port, int actuatorsCnt)
            : TCPclient(server_address, server_port, actuatorsCnt*2*8, actuatorsCnt*2*8)
            {
                this->actuatorsCnt = actuatorsCnt;
            }

            bool Send(std_msgs::Float64* torqueCmd, std_msgs::Float64* velCmd, int cnt);
            mav_msgs::Actuators Receive();
            mav_msgs::Actuators Update(std_msgs::Float64* torqueCmd, std_msgs::Float64* velCmd, int cnt);
        
        private:
            int actuatorsCnt;
    };
}
