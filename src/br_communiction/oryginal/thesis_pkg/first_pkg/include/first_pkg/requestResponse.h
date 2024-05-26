#include "std_msgs/Float64.h"

namespace MM
{
struct RequestResponse
{
	unsigned char inputs[10];
	std_msgs::Float64 registers[20];
	
	RequestResponse()
	{
		memset( this, 0, sizeof( RequestResponse ));
	}
};

}