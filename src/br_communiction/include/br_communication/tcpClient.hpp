#include <string>

namespace MM
{
    class TCPclient
    {
        public:
                TCPclient(std::string server_address, int server_port, int send_size, int recv_size);
        bool sendData(unsigned char* data, size_t size);
        bool receiveData(unsigned char* data, size_t size);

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