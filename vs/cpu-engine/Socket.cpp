#include "pch.h"
#include "Socket.h"

#define MAGIC_NUMBER 0xFF71FE3F

Socket::Socket()
{
    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET)
    {
        std::cout << "Erreur creation socket : " << SOCKETS::GetError() << std::endl;
        return;
    }
    else
        std::cout << "Creation du socket" << std::endl;
}

Socket::~Socket()
{
    SOCKETS::CloseSocket(sock);
}

void Socket::InitADDR(PCSTR path, int port)
{
    if (inet_pton(AF_INET, path, &addr.sin_addr) <= 0)
    {
        std::cout << "Fail to create addr" << std::endl;
        return;
    }
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
}

char* Socket::RecFrom(const char* buf)
{
    std::cout << "Start recv" << std::endl;

    char data[1024 + 1];

    int received = 0;
    sockaddr_in from;
    socklen_t fromlen = sizeof(from);
    received = recvfrom(sock, data, 1024, 0, (sockaddr*)&from, &fromlen);
    if (received == SOCKET_ERROR) {
        std::cerr << "recv failed: " << WSAGetLastError() << std::endl;
    }
    else
    {
        data[received] = 0;

        CheckData(&from, data);
    }
}

void Socket::SendTo(int cmd, void* variable, sockaddr_in pAddr)
{
    //convert void to byte    

    /*uint32_t magic = MAGIC_NUMBER;
    size_t var_len = strlen(variable);
    size_t buf_len = 4 + 1 + var_len;

    char* buf = new char[buf_len];

    size_t offset = 0;

    memcpy(buf + offset, &magic, 4);
    offset += 4;

    uint8_t cmd8 = (uint8_t)cmd;

    memcpy(buf + offset, &cmd8, 1);
    offset++;

    memcpy(buf + offset, variable, var_len);

    int send = sendto(sock, buf, strlen(buf), 0, (sockaddr*)&pAddr, sizeof(pAddr));
    if (send == SOCKET_ERROR)
        std::cout << "Failed to sent" << std::endl;

    delete[] buf;*/
}

void Socket::CheckData(sockaddr_in* from, char data[1024 + 1])
{
    //Check magic number
    char magic_number[4];

    memcpy(magic_number, data, 4);

    char test[4];
    uint32_t magic = MAGIC_NUMBER;
    memcpy(test, &magic, 4);

    if (*magic_number != *test) return;

    std::cout << "magic number correct" << std::endl;

    ReadCMD(from, data);
}

void Socket::ReadCMD(sockaddr_in* from, char data[1024 + 1])
{
    int offset = 4;

    int cmd = 0;

    memcpy(&cmd, data + offset, 1);
    offset++;

    while (cmd != Cmd::END)
    {
        switch (cmd)
        {
        case Cmd::CONNECT:
        {
            char id[1];

            memcpy(id, data + offset, 1);
            offset++;

            ConnectPlayer(from, id);
            offset += 1;
            break;
        }
        case Cmd::POS_PLAYER:
        {
            char pos[12];

            memcpy(pos, data + offset, 12);
            offset += 12;

            ExtractPosPlayer(from, pos);
            offset += 1;
            break;
        }
        }

        memcpy(&cmd, data + offset, 1);
    }

    std::cout << "end read" << std::endl;
}

void Socket::ConnectPlayer(sockaddr_in* from, char data[1])
{
    int id = 0;

    memcpy(&id, data, 1);

    if (m_mPlayers.contains(id))
    {

    }
    else
    {
        m_mPlayers[id] = new PlayerState;
    }

    SendTo(Cmd::SUCCESS_CONNECT, "", *from);
}

void Socket::ExtractPosPlayer(sockaddr_in* from, char data[12])
{
    XMFLOAT3 extractedPos;

    int offset = 0;

    float ext_X, ext_Y, ext_Z;

    memcpy(&ext_X, data, 4);
    offset += 4;

    memcpy(&ext_Y, data + offset, 4);
    offset += 4;
    
    memcpy(&ext_Z, data + offset, 4);

    extractedPos = { ext_X, ext_Y, ext_Z };

    SendTo(Cmd::POS_PLAYER, &extractedPos, *from);
}
