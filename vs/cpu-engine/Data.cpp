#include "pch.h"
#include "Data.h"

void Data::Init(Cmd cmd, void* data, Type type)
{
	mCmd = cmd;
	mData = data;
	mType = type;

	int var_len = 0;
	char* buf = nullptr;

	switch (mType)
	{
	case TYPE_INT:
	{
		var_len = 1;

		buf = new char[var_len + 1];

		memcpy(buf + 1, data, 1);

		break;
	}
	}

	uint8_t cmd8 = (uint8_t)cmd;

	memcpy(buf, &cmd8, 1);

	mByte = buf;

	mSize = 1 + var_len;
}
