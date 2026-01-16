#pragma once
#include "Socket.h"

enum Type {
    TYPE_INT
};

class Data 
{
private:
    Cmd mCmd;
    void* mData;
    Type mType;
    const char* mByte;
    int mSize;

public:
    void Init(Cmd cmd, void* data, Type type);

    const char* GetByte() { return mByte; }
    int GetSize() { return mSize; }
};

