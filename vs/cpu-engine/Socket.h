#pragma once
#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#include "Sockets.h"

enum Cmd {
    NONE,
    CONNECT,
    SUCCESS_CONNECT,
    POS_PLAYER,
    END
};

class PlayerState
{

};

class Socket
{
private:
    std::map<int, PlayerState*>  m_mPlayers;

public:
    SOCKET sock;
    sockaddr_in addr;

    Socket();

    ~Socket();

    virtual void InitADDR(PCSTR path, int port);

    char* RecFrom(const char* buf = "");
    void SendTo(int cmd, void* variable, sockaddr_in pAddr);

    void CheckData(sockaddr_in* from, char data[1024+1]);

private:
    //Receive
    void ReadCMD(sockaddr_in* from, char data[1024 + 1]);

    void ConnectPlayer(sockaddr_in* from, char data[1]);
    void ExtractPosPlayer(sockaddr_in* from, char data[12]);

    
};
