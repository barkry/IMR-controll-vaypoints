#include "std_msgs/Float64.h"

namespace MM
{

union Float64Uni
{
	std_msgs::Float64 f64;
	unsigned char bytes[8];
	
	Float64Uni()
	{
		memset( this, 0, sizeof( Float64Uni ));
	}
};

}