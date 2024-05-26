#include "std_msgs/msg/float64.hpp"
#include <cstring> // for memset

namespace MM
{

union Float64Uni
{
    std_msgs::msg::Float64 f64;
    unsigned char bytes[8];
    
    Float64Uni()
    {
        std::memset(this, 0, sizeof(Float64Uni));
    }
};

}
