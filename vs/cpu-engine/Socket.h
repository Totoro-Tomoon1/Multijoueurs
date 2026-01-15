#pragma once
#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#include "Sockets.h"

class Socket
{
public:
    SOCKET sock;
    sockaddr_in addr;

    Socket();

    ~Socket();

    virtual void InitADDR(PCSTR path, int port);

    void RecFrom(const char* buf = "", int size = 4096 * 2);
    void SendTo(const char* buf, sockaddr_in pAddr);
};
