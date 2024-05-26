#ifndef br_communication_CYCLICTRANSMITTER_HPP
#define br_communication_CYCLICTRANSMITTER_HPP

#include "std_msgs/msg/float64.hpp"
#include "mav_msgs/msg/actuators.hpp"
#include "br_communication/tcpClient.hpp"
#include <vector>

namespace MM
{
    class CyclicTransmitter : public TCPclient
    {
    public:
        CyclicTransmitter(std::string server_address, int server_port, int actuatorsCnt);
        bool Send(std_msgs::msg::Float64* torqueCmd, std_msgs::msg::Float64* velCmd, int cnt);
        mav_msgs::msg::Actuators Receive();
        mav_msgs::msg::Actuators Update(std_msgs::msg::Float64* torqueCmd, std_msgs::msg::Float64* velCmd, int cnt);

    private:
        int actuatorsCnt;
    };
}

#endif // br_communication_CYCLICTRANSMITTER_HPP