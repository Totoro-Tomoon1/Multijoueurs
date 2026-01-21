#include "pch.h"
#include "Tank.h"

#include <iostream>

using namespace Utils;

Tank::Tank()
{
	// material
	m_materialWheels.color = m_color;
	m_materialTurret.color = m_color;
	m_materialCanon.color = m_color;

	// mesh
	m_meshWheels.CreateRectangle(4.0f, 2.5f, 5.0f, m_color);
	m_meshTurret.CreateRectangle(2.5f, 2.0f, 2.5f, m_color);
	m_meshCanon.CreateRectangle(0.5f, 0.5f, 4.0f, m_color);

	// UI
	m_pSprite = cpuEngine.CreateSprite();
	m_pSprite->pTexture = &App::GetInstance().m_texture;
	m_pSprite->CenterAnchor();
	m_pSprite->x = cpuWindow.GetHeight() / 2;
	m_pSprite->y = cpuWindow.GetWidth() / 2;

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

	m_pFire = cpuEngine.CreateEntity();
	m_pFire->pMesh = &App::GetInstance().meshMissile;

	m_pCamera = cpuEngine.GetCamera();
}

Tank::~Tank()
{
}

void Tank::CreateTank()
{
	// pos
	mEcartWT = (m_pEntityWheels->transform.sca.y + m_pEntityTurret->transform.sca.y);
	mEcartTC = (m_pEntityCanon->transform.sca.z + m_pEntityTurret->transform.sca.z);

	m_pEntityTurret->transform.pos.y = m_pEntityWheels->transform.pos.y + mEcartWT;
	m_pEntityCanon->transform.pos.y = m_pEntityTurret->transform.pos.y;
	m_pEntityCanon->transform.pos.z = m_pEntityTurret->transform.pos.z + mEcartTC;
	m_pFire->transform.pos = m_pEntityCanon->transform.pos;
	m_pFire->transform.pos.z += m_pEntityCanon->transform.sca.z * 2;
}

void Tank::DestroyTank()
{
	m_pEntityWheels = cpuEngine.Release(m_pEntityWheels);
	m_pEntityTurret = cpuEngine.Release(m_pEntityTurret);
	m_pEntityCanon = cpuEngine.Release(m_pEntityCanon);
	m_pFire = cpuEngine.Release(m_pFire);
}

void Tank::UpdateTank()
{
	// DeltaTime
	float dt = cpuTime.delta;

	pos = m_pEntityTurret->transform.pos;

	// Input
	if (cpuInput.IsKey('Q'))
	{
		m_pEntityWheels->transform.AddYPR(-dt);

	}
	if (cpuInput.IsKey('D'))
	{
		m_pEntityWheels->transform.AddYPR(dt);

	}
	if (cpuInput.IsKey('S'))
	{
		m_pEntityWheels->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pEntityTurret->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pEntityCanon->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pFire->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pCamera->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
	}
	if (cpuInput.IsKey('Z'))
	{
		m_pEntityWheels->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pEntityTurret->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pEntityCanon->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pFire->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pCamera->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
	}

	if (cpuInput.IsKeyDown(VK_SPACE))
	{
		Missile* newMissile = new Missile();
		newMissile->SetPosition(m_pFire->transform.pos);
		//setdirection

		XMFLOAT3 dirShoot = m_pEntityCanon->transform.dir;

		newMissile->SetDirectoin(dirShoot);
	}

	//std::cout << m_pFire->transform.pos.x << " , " << m_pFire->transform.pos.y << " , " << m_pFire->transform.pos.z << std::endl;
	//std::cout << m_pEntityCanon->transform.pos.x << " , " << m_pEntityCanon->transform.pos.y << " , " << m_pEntityCanon->transform.pos.z << std::endl;


	RotateTank(dt);
}

void Tank::RotateTank(float dt)
{
	if (cpuInput.IsKey(VK_LEFT))
	{
		mAngleLR -= 1.f * dt;
		m_pEntityTurret->transform.AddYPR(-1.f * dt);

		XMFLOAT3 rotateFire = { pos.x, m_pFire->transform.pos.y, pos.z};

		m_pFire->transform.OrbitAroundAxis(rotateFire, CPU_UP, -(mEcartTC + m_pEntityCanon->transform.sca.z * 2), mAngleLR);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_UP, -mEcartTC, mAngleLR);
		m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);

		XMFLOAT3 centerRotat = { pos.x, m_pCamera->transform.pos.y, pos.z };

		m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_UP, 13.f, mAngleLR);
		m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y + 5.0f, m_pEntityTurret->transform.pos.z);
	}
	if (cpuInput.IsKey(VK_RIGHT))
	{
		mAngleLR += 1.f * dt;
		m_pEntityTurret->transform.AddYPR(1.f * dt);

		XMFLOAT3 rotateFire = { pos.x, m_pFire->transform.pos.y, pos.z };

		m_pFire->transform.OrbitAroundAxis(rotateFire, CPU_UP, -(mEcartTC + m_pEntityCanon->transform.sca.z * 2), mAngleLR);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_UP, -mEcartTC, mAngleLR);
		m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);

		XMFLOAT3 centerRotat = { pos.x, m_pCamera->transform.pos.y, pos.z };

		m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_UP, 13.f, mAngleLR);
		m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y + 5.0f, m_pEntityTurret->transform.pos.z);
	}
	if (cpuInput.IsKey(VK_UP))
	{
		mAngleUD -= 1.f * dt;
		if (mAngleUD < - XM_PI / 5)
			mAngleUD = -XM_PI / 5;
		else
		{
			m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);
			m_pFire->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC + m_pEntityCanon->transform.sca.z * 2, mAngleUD);
		}
	}
	if (cpuInput.IsKey(VK_DOWN))
	{
		mAngleUD += 1.f * dt;
		if (mAngleUD > 0)
			mAngleUD = 0;
		else
		{
			m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);
			m_pFire->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC + m_pEntityCanon->transform.sca.z * 2, mAngleUD);
		}
	}
}
