#include "std_msgs/Float64.h"
#include "requestResponse.h"
#include "tcpClient.h"
//#include <vector>

namespace MM
{
    class RequestTransmitter : public TCPclient
    {
        public:
            RequestTransmitter(std::string server_address, int server_port, int sendBytesCnt, int rcvBytesCnt)
            : TCPclient(server_address, server_port, sendBytesCnt, rcvBytesCnt)
            {
                
            }

            MM::RequestResponse Update(unsigned char options, unsigned char *outputs, unsigned char *registers);
        
        private:
            //int actuatorsCnt;
			
			bool Send(unsigned char options, unsigned char *outputs, unsigned char *registers);
            MM::RequestResponse Receive();
    };
}
