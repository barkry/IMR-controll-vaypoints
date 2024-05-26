#include "br_communication/cyclicTransmitter.hpp"
#include "std_msgs/msg/float64.hpp"
#include "mav_msgs/msg/actuators.hpp"
#include <vector>
#include <cstring>

namespace MM
{
    CyclicTransmitter::CyclicTransmitter(std::string server_address, int server_port, int actuatorsCnt)
        : TCPclient(server_address, server_port, actuatorsCnt * 2 * 8, actuatorsCnt * 2 * 8)
    {
        this->actuatorsCnt = actuatorsCnt;
    }

    bool CyclicTransmitter::Send(std_msgs::msg::Float64* torqueCmd, std_msgs::msg::Float64* velCmd, int cnt)
    {
        if (cnt != actuatorsCnt) return false;

        std::vector<unsigned char> buffer(actuatorsCnt * 2 * 8);

        for (int i = 0; i < actuatorsCnt; ++i)
        {
            std::memcpy(&buffer[i * 16], &torqueCmd[i].data, 8);
            std::memcpy(&buffer[i * 16 + 8], &velCmd[i].data, 8);
        }

        return sendData(buffer.data(), buffer.size());
    }

    mav_msgs::msg::Actuators CyclicTransmitter::Receive()
    {
        std::vector<unsigned char> buffer(actuatorsCnt * 2 * 8);
        mav_msgs::msg::Actuators actuators;

        if (receiveData(buffer.data(), buffer.size()))
        {
            actuators.angles.resize(actuatorsCnt);
            actuators.angular_velocities.resize(actuatorsCnt);

            for (int i = 0; i < actuatorsCnt; ++i)
            {
                std::memcpy(&actuators.angles[i], &buffer[i * 16], 8);
                std::memcpy(&actuators.angular_velocities[i], &buffer[i * 16 + 8], 8);
            }
        }

        return actuators;
    }

    mav_msgs::msg::Actuators CyclicTransmitter::Update(std_msgs::msg::Float64* torqueCmd, std_msgs::msg::Float64* velCmd, int cnt)
    {
        if (Send(torqueCmd, velCmd, cnt))
        {
            return Receive();
        }

        return mav_msgs::msg::Actuators();
    }
}