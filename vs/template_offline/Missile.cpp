#include "pch.h"
#include "Missile.h"
#include "Tank.h"

Missile::Missile()
{
	m_pEntity = nullptr;
}

Missile::~Missile()
{
}

void Missile::CreateMissile()
{
	mMaterial.color = cpu::ToColor(0, 0, 0);

	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = &App::GetInstance().meshMissile;
	m_pEntity->pMaterial = &mMaterial;
}

void Missile::DestroyMissile()
{
	m_pEntity = cpuEngine.Release(m_pEntity);
}

void Missile::UpdateMissile()
{
	// DeltaTime
	float dt = cpuTime.delta;

	float speed = 10.0f * dt;

	m_pEntity->transform.Move(speed);
}

void Missile::SetPosition(XMFLOAT3 pos)
{
	m_pEntity->transform.pos = pos;
}

