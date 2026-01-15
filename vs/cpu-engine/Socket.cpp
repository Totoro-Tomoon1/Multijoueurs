#include "pch.h"
#include "Socket.h"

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

void Socket::RecFrom(const char* buf, int size)
{
    std::cout << "Start recv" << std::endl;

    const int test = size + 1;

    char* data = (char*)malloc(test * sizeof(char));
    if (data == NULL) return;

    std::string response;
    int received = 0;
    sockaddr_in from;
    socklen_t fromlen = sizeof(from);
    received = recvfrom(sock, data, size, 0, (sockaddr*)&from, &fromlen);
    if (received == SOCKET_ERROR) {
        std::cerr << "recv failed: " << WSAGetLastError() << std::endl;
    }
    else
    {
        response.append(data, received);

        std::cout << response << std::endl;
    }

    free(data);
}

void Socket::SendTo(const char* buf, sockaddr_in pAddr)
{
    int send = sendto(sock, buf, strlen(buf), 0, (sockaddr*)&pAddr, sizeof(pAddr));
    if (send == SOCKET_ERROR)
        std::cout << "Failed to sent" << std::endl;
}
