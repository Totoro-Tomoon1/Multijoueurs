#include "pch.h"
#include "Tank.h"

#include <iostream>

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
		m_pEntityWheels->transform.pos.x -= 7.5f * dt;
		m_pEntityTurret->transform.pos.x -= 7.5f * dt;
		m_pEntityCanon->transform.pos.x -= 7.5f * dt;
		m_pFire->transform.pos.x -= 7.5f * dt;
		m_pCamera->transform.pos.x -= 7.5f * dt;
	}
	if (cpuInput.IsKey('D'))
	{
		m_pEntityWheels->transform.pos.x += 7.5f * dt;
		m_pEntityTurret->transform.pos.x += 7.5f * dt;
		m_pEntityCanon->transform.pos.x += 7.5f * dt;
		m_pFire->transform.pos.x += 7.5f * dt;
		m_pCamera->transform.pos.x += 7.5f * dt;
	}
	if (cpuInput.IsKey('S'))
	{
		m_pEntityWheels->transform.pos.z -= 7.5f * dt;
		m_pEntityTurret->transform.pos.z -= 7.5f * dt;
		m_pEntityCanon->transform.pos.z -= 7.5f * dt;
		m_pFire->transform.pos.z -= 7.5f * dt;
		m_pCamera->transform.pos.z -= 7.5f * dt;
	}
	if (cpuInput.IsKey('Z'))
	{
		m_pEntityWheels->transform.pos.z += 7.5f * dt;
		m_pEntityTurret->transform.pos.z += 7.5f * dt;
		m_pEntityCanon->transform.pos.z += 7.5f * dt;
		m_pFire->transform.pos.z += 7.5f * dt;
		m_pCamera->transform.pos.z += 7.5f * dt;
	}

	if (cpuInput.IsKeyDown(VK_SPACE))
	{
		Missile* newMissile = new Missile();
		newMissile->SetPosition(m_pFire->transform.pos);
		//setdirection

		XMFLOAT3 dirShoot = m_pEntityCanon->transform.dir;

		newMissile->SetDirectoin(dirShoot);


		std::cout << m_pFire->transform.pos.x << " , " << m_pFire->transform.pos.y << " , " << m_pFire->transform.pos.z << std::endl;
		std::cout << newMissile->GetPositon().x << " , " << newMissile->GetPositon().y << " , " << newMissile->GetPositon().z << std::endl;

	}

	/*if (m_vMissiles.size() > 0)
	{
		for (Missile* missile : m_vMissiles)
		{
			missile->UpdateMissile();

			if (missile->GetPositon().x >= 800.0f || missile->GetPositon().z >= 800.0f)
			{
				m_vMissiles.erase(m_vMissiles.begin());
				missile->DestroyMissile();
			}
		}
	}*/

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

		//std::cout << mAngleLR << std::endl;

		XMFLOAT3 centerRotat = { pos.x, m_pCamera->transform.pos.y, pos.z };

		m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_UP, 13.f, mAngleLR);
		m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y, m_pEntityTurret->transform.pos.z);

		/*if (m_vMissiles.size() > 0)
		{
			for (Missile* missile : m_vMissiles)
			{
 				missile->SetDirectoin(missile->GetDirection().x - mAngleLR, missile->GetDirection().y, missile->GetDirection().z - mAngleLR);
			}
		}*/
	}
	if (cpuInput.IsKey(VK_RIGHT))
	{
		mAngleLR += 1.f * dt;
		m_pEntityTurret->transform.AddYPR(1.f * dt);

		XMFLOAT3 rotateFire = { pos.x, m_pFire->transform.pos.y, pos.z };

		m_pFire->transform.OrbitAroundAxis(rotateFire, CPU_UP, -(mEcartTC + m_pEntityCanon->transform.sca.z * 2), mAngleLR);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_UP, -mEcartTC, mAngleLR);
		m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);

		//std::cout << mAngleLR << std::endl;

		XMFLOAT3 centerRotat = { pos.x, m_pCamera->transform.pos.y, pos.z };

		m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_UP, 13.f, mAngleLR);
		m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y, m_pEntityTurret->transform.pos.z);
	}
	if (cpuInput.IsKey(VK_UP))
	{
		mAngleUD -= 1.f * dt;
		if (mAngleUD < - XM_PI / 3)
			mAngleUD = -XM_PI / 3;
		else
		{
			//m_pEntityCanon->transform.AddYPR(0.0f, -1.f * dt);
			//m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_RIGHT, mEcartTC, mAngleUD);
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
			//m_pEntityCanon->transform.AddYPR(0.0f, 1.f * dt);
			//m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_RIGHT, mEcartTC, mAngleUD);
			m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);
			m_pFire->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC + m_pEntityCanon->transform.sca.z * 2, mAngleUD);
		}
	}
}
