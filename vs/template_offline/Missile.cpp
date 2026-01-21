#include "pch.h"
#include "Missile.h"
#include "Tank.h"

#include <iostream>

Missile::Missile()
{
	mMaterial.color = cpu::ToColor(0, 0, 0);

	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = &App::GetInstance().meshMissile;
	m_pEntity->pMaterial = &mMaterial;

	m_pFSM = cpuEngine.CreateFSM(this);
	m_pFSM->SetGlobal<StateMissileGlobal>();
}

Missile::~Missile()
{
}

void Missile::DestroyMissile()
{
	m_pEntity = cpuEngine.Release(m_pEntity);
}

void Missile::UpdateMissile()
{
	// DeltaTime
	float dt = cpuTime.delta;

	m_pEntity->transform.Move(speed * dt);
}

void Missile::SetPosition(XMFLOAT3 pos)
{
	m_pEntity->transform.pos = pos;
}

XMFLOAT3 Missile::GetPositon()
{
	return m_pEntity->transform.pos;
}

void Missile::SetDirectoin(XMFLOAT3 dir)
{
	m_pEntity->transform.dir = dir;
}

XMFLOAT3 Missile::GetDirection()
{
	return m_pEntity->transform.dir;
}

///StateMachine

void StateMissileGlobal::OnExecute(Missile& cur) 
{
	cur.UpdateMissile();
};