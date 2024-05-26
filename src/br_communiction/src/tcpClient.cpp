#include "br_communication/tcpClient.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <strings.h>

#include <iostream>
#include <sstream>
//#include <string>

MM::TCPclient::TCPclient(std::string server_address, int server_portno, int sendBytesCnt, int receiveBytesCnt)
{
    this->server_address = server_address;
    this->server_portno = server_portno;
    this->sendBytesCnt = sendBytesCnt;
    this->receiveBytesCnt = receiveBytesCnt;
    this->txBuffer = new unsigned char[sendBytesCnt];
    this->rxBuffer = new unsigned char[receiveBytesCnt];
    initTcpClient();
}

void MM::TCPclient::initTcpClient()
{
	std::string interface_name ="eno1";
    connected = false;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    // Ustawienie opcji wyłączenia opóźnienia wysyłania
    int flag = 1;
    int result = setsockopt(sockfd, IPPROTO_TCP, 1, (char *) &flag, sizeof(int));
    if (result < 0) {
        std::cout<<"Nie udalo sie wylaczyc opoznienia."<<std::endl;
    }

    struct sockaddr_in local_addr;
    bzero((char *) &local_addr, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_addr.s_addr = INADDR_ANY; // Dla IPv4

    if (setsockopt(sockfd, SOL_SOCKET, SO_BINDTODEVICE, interface_name.c_str(), interface_name.length()) < 0)
    {
        std::cout << "Nie udalo sie przypisac gniazda do interfejsu: " << interface_name << std::endl;
        return;
    }
}

void MM::TCPclient::connectToServer()
{
    connectTcpClient();
}

void MM::TCPclient::disconnect()
{
	endConnection();
}

void MM::TCPclient::connectTcpClient()
{
    struct sockaddr_in serv_addr;
    std::cout << "connecting..." << std::endl;
    connected = false;
    serv_addr.sin_family = AF_INET;  

    if (inet_pton(AF_INET, server_address.c_str(), &serv_addr.sin_addr) > 0)     
    {   
        serv_addr.sin_port = htons(this->server_portno);
    
        if (connect(sockfd,(struct sockaddr *)&serv_addr,sizeof(serv_addr)) == 0)
        {
            std::cout << "connected" << std::endl;
            connected = true;
        }
    }
}
bool MM::TCPclient::isConnected()
{
    return connected;
}

bool MM::TCPclient::sendData()
{
    bool result = false;

    if(checkConnectionStatus())
    {
        int n = write(sockfd,txBuffer,sendBytesCnt);
        if (n >= 0) 
            result = true;

        else
            endConnection();
    }
    return result;
}

bool MM::TCPclient::receiveData()
{
    bool result = false;
    
    if(checkConnectionStatus())
    {
    bzero(rxBuffer, receiveBytesCnt);
    int n = read(sockfd, rxBuffer, receiveBytesCnt);
    if (n >= 0) 
    {
    	std::cout << "bytes received: " << n << std::endl;
    	/*
		std::stringstream s;     
    	for(int i = 0; i < receiveBytesCnt; i++)
    		s << std::hex << (unsigned int)rxBuffer[i] << " ";
	    std::cout << "New data:" << s.str() << std::endl;
		*/
        result = true;	    
    }
    else
        endConnection();
    }
    return result;
}

void MM::TCPclient::endConnection()
{
    connected = false;
    close(sockfd);
}

bool MM::TCPclient::checkConnectionStatus()
{
    if(isConnected())
        return true;

    initTcpClient();
    connectTcpClient();

    return isConnected();
}
