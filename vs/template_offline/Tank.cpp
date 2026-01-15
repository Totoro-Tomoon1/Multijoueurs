#include "pch.h"
#include "Tank.h"

Tank::Tank()
{
	m_pEntity = nullptr;
}

Tank::~Tank()
{
}

void Tank::CreateTank()
{
	m_material.color = m_color;
	m_mesh.CreateCube(2.5f, m_color);

	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = &m_mesh;
	m_pEntity->pMaterial = &m_material;
}

void Tank::DestroyTank()
{
	m_pEntity = cpuEngine.Release(m_pEntity);
}

void Tank::DrawTank()
{
	CreateTank();
}

void Tank::UpdateTank()
{
	// DeltaTime
	float dt = cpuTime.delta;

	// Input
	if (cpuInput.IsKey('Q'))
		m_pEntity->transform.pos.x -= 7.5f * dt;
	if (cpuInput.IsKey('D'))
		m_pEntity->transform.pos.x += 7.5f * dt;
	if (cpuInput.IsKey('S'))
		m_pEntity->transform.pos.z -= 7.5f * dt;
	if (cpuInput.IsKey('Z'))
		m_pEntity->transform.pos.z += 7.5f * dt;
}