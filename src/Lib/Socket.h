#pragma once
#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#include "SOCKETS.h"

#include <functional>

enum Cmd {
    NONE,
    CONNECT,/*
    SUCCESS_CONNECT,*/
    POS_PLAYER,
    END
};

class Data;

class PlayerData
{
public:
    sockaddr_in ip;
    std::vector<Data> mMsg;
    int idMsg = 1; // 0 < idMsg < 256
    int lastIdMsg = 0;
};

class Socket
{
private:
    std::map<int, PlayerData> m_mProfils;

    std::map<Cmd, std::function<void(const char*)>> m_mFunction;

public:
    SOCKET sock;
    sockaddr_in addr;

    Socket();

    ~Socket();

    virtual void InitADDR(PCSTR path, int port);

    char* RecFrom(const char* buf = "");
    void SendTo(Data data, int to);
    void FinalSend();

    void CheckData(sockaddr_in* from, char data[1024+1]);

    void CreateProfils(int id, sockaddr_in addr);

    void LinkCmdFunc(Cmd cmd, std::function<void(const char*)> function);

private:
    void ReadCMD(sockaddr_in* from, char data[1024 + 1]);

    void ConnectPlayer(sockaddr_in* from, char data[1]);
    void ExtractPosPlayer(char data[12]);
};
