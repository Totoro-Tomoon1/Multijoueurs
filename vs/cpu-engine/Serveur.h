#pragma once
#include "Socket.h"

class Serveur : public Socket
{
public:
	void InitADDR(PCSTR path, int port) override;
};

