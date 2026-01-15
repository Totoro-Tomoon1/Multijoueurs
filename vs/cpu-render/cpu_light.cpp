#include "pch.h"

cpu_light::cpu_light()
{
	dir = { -1.0f, -2.0f, 0.5f };
	XMStoreFloat3(&dir, XMVector3Normalize(XMLoadFloat3(&dir)));
	ambient = 1.f;
}
