#include "pch.h"
#include "Tank.h"

#include <iostream>

using namespace Utils;

Tank::Tank()
{
	// Material
	m_materialWheels.color = m_color;
	m_materialTurret.color = m_color;
	m_materialCanon.color = m_color;

	// Mesh
	m_meshWheels.CreateRectangle(4.0f, 2.5f, 5.0f, m_color);
	m_meshTurret.CreateRectangle(2.5f, 2.0f, 2.5f, m_color);
	m_meshCanon.CreateRectangle(0.5f, 0.5f, 4.0f, m_color);

	// Init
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

	m_pChains1 = cpuEngine.CreateEntity();
	m_pChains1->pMesh = &App::GetInstance().meshMissile;
	m_pChains2 = cpuEngine.CreateEntity();
	m_pChains2->pMesh = &App::GetInstance().meshMissile;

	// Particle
	cpuEngine.GetParticleData()->Create(100);
	cpuEngine.GetParticlePhysics()->gy = -0.5f;
	m_pEmitter1 = cpuEngine.CreateParticleEmitter();
	m_pEmitter1->density = 3000.0f;
	m_pEmitter1->colorMin = cpu::ToColor(0, 0, 0);
	m_pEmitter1->colorMax = cpu::ToColor(0, 0, 0);
	m_pEmitter2 = cpuEngine.CreateParticleEmitter();
	m_pEmitter2->density = 3000.0f;
	m_pEmitter2->colorMin = cpu::ToColor(0, 0, 0);
	m_pEmitter2->colorMax = cpu::ToColor(0, 0, 0);

	// Camera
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

	m_pEntityWheels->transform.pos.y = 2.5f;

	m_pEntityTurret->transform.pos = m_pEntityWheels->transform.pos;
	m_pEntityCanon->transform.pos = m_pEntityTurret->transform.pos;
	m_pFire->transform.pos = m_pEntityCanon->transform.pos;
	m_pChains1->transform.pos = { m_pEntityWheels->transform.pos.x - 1.5f, m_pEntityWheels->transform.pos.y - 1.25f, m_pEntityWheels->transform.pos.z - 2.0f };
	m_pChains2->transform.pos = { m_pEntityWheels->transform.pos.x + 1.5f, m_pEntityWheels->transform.pos.y - 1.25f, m_pEntityWheels->transform.pos.z - 2.0f };

	m_pEntityTurret->transform.pos.y = m_pEntityWheels->transform.pos.y + mEcartWT;
	m_pEntityCanon->transform.pos.y = m_pEntityTurret->transform.pos.y;
	m_pEntityCanon->transform.pos.z = m_pEntityTurret->transform.pos.z + mEcartTC;
	m_pFire->transform.pos.z += m_pEntityCanon->transform.sca.z * 2;
	m_pEmitter1->pos = m_pChains1->transform.pos;
	m_pEmitter2->pos = m_pChains2->transform.pos;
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
	dt = cpuTime.delta;

	posTurret = m_pEntityTurret->transform.pos;

	mShootProgress -= dt;

	// Input
	if (cpuInput.IsKey('Q') || cpuInput.IsKey('A'))
	{
		mAngleLR -= 1.f * dt;

		m_pEntityWheels->transform.AddYPR(-dt);

		XMFLOAT3 rotateEmitter = { m_pEntityWheels->transform.pos.x, 1.25f, m_pEntityWheels->transform.pos.z };

		m_pChains1->transform.OrbitAroundAxis(rotateEmitter, CPU_UP, 2.5f, mAngleLR);
		m_pChains2->transform.OrbitAroundAxis(rotateEmitter, CPU_UP, 2.5f, mAngleLR);
		m_pEmitter1->pos = m_pChains1->transform.pos;
		m_pEmitter2->pos = m_pChains1->transform.pos;
	}
	if (cpuInput.IsKey('D'))
	{
		mAngleLR += 1.f * dt;

		m_pEntityWheels->transform.AddYPR(dt);

		XMFLOAT3 rotateEmitter = { m_pEntityWheels->transform.pos.x, 1.25f, m_pEntityWheels->transform.pos.z };

		m_pChains1->transform.OrbitAroundAxis(rotateEmitter, CPU_UP, 2.5f, mAngleLR);
		m_pChains2->transform.OrbitAroundAxis(rotateEmitter, CPU_UP, 2.5f, mAngleLR);
		m_pEmitter1->pos = m_pChains1->transform.pos;
		m_pEmitter2->pos = m_pChains1->transform.pos;
	}
	if (cpuInput.IsKey('S'))
	{
		if (IsIn(m_pEntityWheels->transform.pos))
		{
			m_pEntityWheels->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pEntityTurret->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pEntityCanon->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pFire->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pChains1->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pChains2->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pEmitter1->pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pEmitter2->pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pCamera->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		}
	}
	if (cpuInput.IsKey('Z') || cpuInput.IsKey('W'))
	{
		if (IsIn(m_pEntityWheels->transform.pos))
		{
			m_pEntityWheels->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pEntityTurret->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pEntityCanon->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pFire->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pChains1->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pChains2->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pEmitter1->pos += m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pEmitter2->pos += m_pEntityWheels->transform.dir * dt * mSpeed;
			m_pCamera->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		}
	}

	if (cpuInput.IsKeyDown(VK_SPACE))
	{
		Shooting(dt);
	}

	RotateTank(dt);
}

void Tank::RotateTank(float dt)
{
	if (cpuInput.IsKey(VK_LEFT))
	{
		mAngleLR -= 1.f * dt;
		m_pEntityTurret->transform.AddYPR(-1.f * dt);

		XMFLOAT3 rotateFire = { posTurret.x, m_pFire->transform.pos.y, posTurret.z};

		m_pFire->transform.OrbitAroundAxis(rotateFire, CPU_UP, -(mEcartTC + m_pEntityCanon->transform.sca.z * 2), mAngleLR);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_UP, -mEcartTC, mAngleLR);
		m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);

		XMFLOAT3 centerRotat = { posTurret.x, m_pCamera->transform.pos.y, posTurret.z };

		m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_UP, -App::GetInstance().mCameraZ, mAngleLR);
		m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y + 5.0f, m_pEntityTurret->transform.pos.z);
	}
	if (cpuInput.IsKey(VK_RIGHT))
	{
		mAngleLR += 1.f * dt;
		m_pEntityTurret->transform.AddYPR(1.f * dt);

		XMFLOAT3 rotateFire = { posTurret.x, m_pFire->transform.pos.y, posTurret.z };

		m_pFire->transform.OrbitAroundAxis(rotateFire, CPU_UP, -(mEcartTC + m_pEntityCanon->transform.sca.z * 2), mAngleLR);
		m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, CPU_UP, -mEcartTC, mAngleLR);
		m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);

		XMFLOAT3 centerRotat = { posTurret.x, m_pCamera->transform.pos.y, posTurret.z };

		m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_UP, -App::GetInstance().mCameraZ, mAngleLR);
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
			m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC, mAngleUD);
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
			m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC, mAngleUD);
		}
	}
}

void Tank::TakeDamage()
{
	mLife -= 1;
}

bool Tank::IsDead()
{
	if (mLife == 0)
		return true;

	return false;
}

bool Tank::IsIn(XMFLOAT3 pos)
{
	if (pos.x < -250.f)
	{
		m_pEntityWheels->transform.pos.x = -240.0f;
		ResetPos();
		return false;
	}
	if (pos.z < -250.f)
	{
		m_pEntityWheels->transform.pos.z = -240.0f;
		ResetPos();
		return false;
	}
	if (pos.x > 250.f)
	{
		m_pEntityWheels->transform.pos.x = 240.0f;
		ResetPos();
		return false;
	}
	if (pos.z > 250.f)
	{
		m_pEntityWheels->transform.pos.z = 240.0f;
		ResetPos();
		return false;
	}

	return true;
}

void Tank::Shooting(float dt)
{
	if (mShootProgress <= 0.0f)
	{
		mShootProgress = mShootTime;

		Missile* newMissile = new Missile();
		newMissile->SetPosition(m_pFire->transform.pos);

		// SetDirection 
		XMFLOAT3 dirShoot = m_pEntityCanon->transform.dir;

		newMissile->SetDirectoin(dirShoot);
	}
}

void Tank::ResetPos()
{
	m_pEntityTurret->transform.pos = m_pEntityWheels->transform.pos + m_pEntityWheels->transform.dir;
	m_pEntityCanon->transform.pos = m_pEntityTurret->transform.pos + m_pEntityWheels->transform.dir;
	m_pFire->transform.pos = m_pEntityCanon->transform.pos + m_pEntityWheels->transform.dir;
	m_pEmitter1->pos = m_pEntityWheels->transform.pos + m_pEntityWheels->transform.dir;
	m_pCamera->transform.pos = m_pEntityTurret->transform.pos + m_pEntityWheels->transform.dir;

	m_pEntityTurret->transform.pos.y = m_pEntityWheels->transform.pos.y + mEcartWT;
	m_pEntityCanon->transform.pos.y = m_pEntityTurret->transform.pos.y;
	m_pEntityCanon->transform.pos.z = m_pEntityTurret->transform.pos.z + mEcartTC;
	m_pFire->transform.pos.z += m_pEntityCanon->transform.sca.z * 2;
	m_pEmitter1->pos += { -1.5f, -1.25f, -2.0f };
	m_pCamera->transform.pos += { 0.0f, 5.0f, App::GetInstance().mCameraZ };
	m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y + 5.0f, m_pEntityTurret->transform.pos.z);
}
