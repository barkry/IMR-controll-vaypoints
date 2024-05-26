//#include <stdio.h>
//#include <sys/types.h>
//#include <sys/socket.h>
//#include <netinet/in.h>
//#include <netdb.h>
//#include <arpa/inet.h>

#include <string>

namespace MM
{
    class TCPclient
    {
        public:
            TCPclient(std::string server_address, int server_portno, int sendBytesCnt, int receiveBytesCnt);

            void connectToServer();
			void disconnect();
            bool isConnected();

        protected:
            int sendBytesCnt;
            int receiveBytesCnt;

            unsigned char* txBuffer;
            unsigned char* rxBuffer;

            bool sendData();
            bool receiveData();

        private: 
            int sockfd;             
            int server_portno;
            std::string server_address;
            bool connected;

            void initTcpClient();
            void connectTcpClient();
            bool checkConnectionStatus();
            void endConnection();
    };
}
