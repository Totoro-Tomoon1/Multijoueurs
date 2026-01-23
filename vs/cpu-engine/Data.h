#pragma once
#include "Socket.h"


enum Type {
    TYPE_INT1,
    TYPE_INT4,
};

class Data 
{
private:
    Cmd mCmd;
    void* mData = nullptr;
    Type mType;
    const char* mByte;
    int mSize;

public:
    void Init(Cmd cmd, void* data, Type type);
    //void ByteInit(Type type, const char* byte);

    const char* GetByte() { return mByte; }
    int GetSize() { return mSize; }
    

private:
    void convert(int i);
    void convert(float f);
    void convert(char c);
    
};

