#pragma once
#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#include "Sockets.h"

enum Cmd {
    NONE,
    CONNECT,
    POS_PLAYER
};

class Socket
{
public:
    SOCKET sock;
    sockaddr_in addr;

    Socket();

    ~Socket();

    virtual void InitADDR(PCSTR path, int port);

    char* RecFrom(const char* buf = "");
    void SendTo(int cmd, void* variable, sockaddr_in pAddr);

    void CheckData(char data[1024+1]);

private:
    void ExtractPosPlayer(char data[12]);

    
};
