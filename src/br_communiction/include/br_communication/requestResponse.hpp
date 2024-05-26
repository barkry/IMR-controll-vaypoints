#include "std_msgs/msg/float64.hpp"
#include <cstring> // for memset

namespace MM
{
struct RequestResponse
{
    unsigned char inputs[10];
    std_msgs::msg::Float64 registers[20];
    
    RequestResponse()
    {
        std::memset(this, 0, sizeof(RequestResponse));
    }
};

}
