#include "pch.h"
#include "Serveur.h"

void Serveur::InitADDR(PCSTR path, int port)
{
    Socket::InitADDR(path, port);

    addr.sin_addr.s_addr = ADDR_ANY;

    if (bind(sock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        std::cout << "Fail to bind" << std::endl;
        return;
    }
    else
    {
        std::cout << "Bind done with success" << std::endl;
    }
}
