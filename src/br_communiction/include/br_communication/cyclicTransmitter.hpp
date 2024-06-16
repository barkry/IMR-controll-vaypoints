#include "std_msgs/msg/float64.hpp"
#include "mav_msgs/msg/actuators.hpp"
#include "tcpClient.hpp"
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

            bool Send(std_msgs::msg::Float64* torqueCmd, std_msgs::msg::Float64* velCmd, int cnt);
            mav_msgs::msg::Actuators Receive();
            mav_msgs::msg::Actuators Update(std_msgs::msg::Float64* torqueCmd, std_msgs::msg::Float64* velCmd, int cnt);
        
        private:
            int actuatorsCnt;
    };
}
