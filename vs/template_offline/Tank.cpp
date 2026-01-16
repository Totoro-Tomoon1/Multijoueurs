#include "pch.h"
#include "Tank.h"

Tank::Tank()
{
	m_pEntityWheels = nullptr;
	m_pEntityTurret = nullptr;
	m_pEntityCanon = nullptr;
}

Tank::~Tank()
{
}

void Tank::CreateTank()
{
	// material
	m_materialWheels.color = m_color;
	m_materialTurret.color = m_color;
	m_materialCanon.color = m_color;
	// mesh
	m_meshWheels.CreateRectangle(4.0f, 2.5f, 5.0f, m_color);
	m_meshTurret.CreateRectangle(2.5f, 2.0f, 2.5f, m_color);
	m_meshCanon.CreateRectangle(0.5f, 0.5f, 4.0f, m_color);

	// init
	m_pEntityWheels = cpuEngine.CreateEntity();
	m_pEntityWheels->pMesh = &m_meshWheels;
	m_pEntityWheels->pMaterial = &m_materialWheels;

	m_pEntityTurret = cpuEngine.CreateEntity();
	m_pEntityTurret->pMesh = &m_meshTurret;
	m_pEntityTurret->pMaterial = &m_materialTurret;

	m_pEntityCanon = cpuEngine.CreateEntity();
	m_pEntityCanon->pMesh = &m_meshCanon;
	m_pEntityCanon->pMaterial = &m_materialCanon;

	// pos
	mEcartWT = (m_pEntityWheels->transform.sca.y + m_pEntityTurret->transform.sca.y);
	mEcartTC = (m_pEntityCanon->transform.sca.z + m_pEntityTurret->transform.sca.z);
	pos = &m_pEntityTurret->transform.pos;
	pos->y += 5.0f;

	m_pEntityTurret->transform.pos.y = m_pEntityWheels->transform.pos.y + mEcartWT;
	m_pEntityCanon->transform.pos.y = m_pEntityTurret->transform.pos.y;
	m_pEntityCanon->transform.pos.z = m_pEntityTurret->transform.pos.z + mEcartTC;
}

void Tank::DestroyTank()
{
	m_pEntityWheels = cpuEngine.Release(m_pEntityWheels);
	m_pEntityTurret = cpuEngine.Release(m_pEntityTurret);
	m_pEntityCanon = cpuEngine.Release(m_pEntityCanon);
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
	{
		m_pEntityWheels->transform.pos.x -= 7.5f * dt;
		m_pEntityTurret->transform.pos.x -= 7.5f * dt;
		m_pEntityCanon->transform.pos.x -= 7.5f * dt;
	}
	if (cpuInput.IsKey('D'))
	{
		m_pEntityWheels->transform.pos.x += 7.5f * dt;
		m_pEntityTurret->transform.pos.x += 7.5f * dt;
		m_pEntityCanon->transform.pos.x += 7.5f * dt;
	}
	if (cpuInput.IsKey('S'))
	{
		m_pEntityWheels->transform.pos.z -= 7.5f * dt;
		m_pEntityTurret->transform.pos.z -= 7.5f * dt;
		m_pEntityCanon->transform.pos.z -= 7.5f * dt;
	}
	if (cpuInput.IsKey('Z'))
	{
		m_pEntityWheels->transform.pos.z += 7.5f * dt;
		m_pEntityTurret->transform.pos.z += 7.5f * dt;
		m_pEntityCanon->transform.pos.z += 7.5f * dt;
	}
	RotateTank(dt);
}

void Tank::RotateTank(float dt)
{
	if (cpuInput.IsKey(VK_LEFT))
	{
		mAngle -= 1.f * dt;
		m_pEntityTurret->transform.AddYPR(-1.f * dt);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_UP, 13.f, mAngle);

		cpuEngine.GetCamera()->transform.OrbitAroundAxis(*pos, CPU_UP, 13.f, mAngle);
		cpuEngine.GetCamera()->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y, m_pEntityTurret->transform.pos.z);
	}
	if (cpuInput.IsKey(VK_RIGHT))
	{
		mAngle += 1.f * dt;
		m_pEntityTurret->transform.AddYPR(1.f * dt);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_UP, 13.f, mAngle);

		XMFLOAT3 centerRotate = {pos->x, cpuEngine.GetCamera()->transform.pos.y, pos->z};

		cpuEngine.GetCamera()->transform.OrbitAroundAxis(centerRotate, CPU_UP, 13.f, mAngle);
		cpuEngine.GetCamera()->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y, m_pEntityTurret->transform.pos.z);
	}
	if (cpuInput.IsKey(VK_UP))
	{
		mAngle -= 1.f * dt;
		m_pEntityTurret->transform.AddXPR(-1.f * dt);
		m_pEntityCanon->transform.AddXPR(-1.f * dt);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_RIGHT, mEcartTC, mAngle);
		cpuEngine.GetCamera()->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_RIGHT, -13.f, mAngle);
		cpuEngine.GetCamera()->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y, m_pEntityTurret->transform.pos.z);
	}
	if (cpuInput.IsKey(VK_DOWN))
	{
		mAngle += 1.f * dt;
		m_pEntityTurret->transform.AddXPR(1.f * dt);
		m_pEntityCanon->transform.AddXPR(1.f * dt);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_RIGHT, mEcartTC, mAngle);
		cpuEngine.GetCamera()->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_RIGHT, -13.f, mAngle);
		cpuEngine.GetCamera()->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y, m_pEntityTurret->transform.pos.z);
	}
}
