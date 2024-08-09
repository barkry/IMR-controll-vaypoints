#include "br_communication/tcpClient.hpp"

#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h> // Dodanie tego nagłówka
#include <netdb.h>
#include <arpa/inet.h>
#include <iostream>

namespace MM
{
    TCPclient::TCPclient(std::string server_address, int server_portno, int sendBytesCnt, int receiveBytesCnt)
        : server_address(server_address), server_portno(server_portno), sendBytesCnt(sendBytesCnt), receiveBytesCnt(receiveBytesCnt)
    {
        txBuffer = new unsigned char[sendBytesCnt];
        rxBuffer = new unsigned char[receiveBytesCnt];
        initTcpClient();
    }

    void TCPclient::connectToServer()
    {
        connectTcpClient();
    }

    void TCPclient::disconnect()
    {
        endConnection();
    }

    bool TCPclient::isConnected()
    {
        return connected;
    }

    bool TCPclient::sendData()
    {
        if (checkConnectionStatus())
        {
            int n = write(sockfd, txBuffer, sendBytesCnt);
            if (n >= 0)
                return true;
            else
                endConnection();
        }
        return false;
    }

    bool TCPclient::receiveData()
    {
        if (checkConnectionStatus())
        {
            bzero(rxBuffer, receiveBytesCnt);
            int n = read(sockfd, rxBuffer, receiveBytesCnt);
            if (n >= 0)
            {
                //std::cout << "bytes received: " << n << std::endl;
                return true;
            }
            else
                endConnection();
        }
        return false;
    }

    void TCPclient::initTcpClient()
    {
        std::string interface_name = "enp8s0";
        connected = false;
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        
        // Ustawienie opcji wyłączenia opóźnienia wysyłania
        int flag = 1;
        if (setsockopt(sockfd, IPPROTO_TCP, TCP_NODELAY, (char *) &flag, sizeof(int)) < 0)
        {
            std::cerr << "Failed to disable Nagle's algorithm." << std::endl;
        }

        struct sockaddr_in local_addr;
        bzero((char *) &local_addr, sizeof(local_addr));
        local_addr.sin_family = AF_INET;
        local_addr.sin_addr.s_addr = INADDR_ANY; // Dla IPv4

        if (setsockopt(sockfd, SOL_SOCKET, SO_BINDTODEVICE, interface_name.c_str(), interface_name.length()) < 0)
        {
            std::cerr << "Failed to bind socket to interface: " << interface_name << std::endl;
        }
    }

    void TCPclient::connectTcpClient()
    {
        struct sockaddr_in serv_addr;
        std::cout << "connecting..." << std::endl;
        connected = false;
        serv_addr.sin_family = AF_INET;  

        if (inet_pton(AF_INET, server_address.c_str(), &serv_addr.sin_addr) > 0)     
        {   
            serv_addr.sin_port = htons(server_portno);
        
            if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == 0)
            {
                std::cout << "connected" << std::endl;
                connected = true;
            }
        }
    }

    bool TCPclient::checkConnectionStatus()
    {
        if (isConnected())
            return true;

        initTcpClient();
        connectTcpClient();

        return isConnected();
    }

    void TCPclient::endConnection()
    {
        connected = false;
        close(sockfd);
    }
}
