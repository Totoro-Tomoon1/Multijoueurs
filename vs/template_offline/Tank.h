#pragma once
#include "pch.h"
#include "Missile.h"

class Tank
{
	cpu_entity* m_pEntityWheels = nullptr;
	cpu_entity* m_pEntityTurret = nullptr;
	cpu_entity* m_pEntityCanon = nullptr;
	cpu_entity* m_pFire = nullptr;

	cpu_entity* m_pChains1;
	cpu_entity* m_pChains2;
	cpu_particle_emitter* m_pEmitter1;
	cpu_particle_emitter* m_pEmitter2;

	cpu_camera* m_pCamera = nullptr;

	// Ressources
	cpu_mesh m_meshWheels;
	cpu_mesh m_meshTurret;
	cpu_mesh m_meshCanon;
	cpu_material m_materialWheels;
	cpu_material m_materialTurret;
	cpu_material m_materialCanon;

	XMFLOAT3 m_color = cpu::ToColor(200, 50, 50);	// mettre en aleatoire et garder pour le respawn sur un .txt

	// variables
	XMFLOAT3 posTurret;

	float dt;

	int mLife = 50.0f;
	int mMaxLife = 50.0f;

	float mSpeed = 10.0f;

	float mAngleLR = 0.0f;
	float mTankLR = 0.0f;
	float mAngleUD = 0.0f;

	float mEcartWT = 0.0f;
	float mEcartTC = 0.0f;

	float mShootTime = 1.0f;
	float mShootProgress = mShootTime;

public:
	Tank();
	~Tank();

	void CreateTank();
	void DestroyTank();

	void UpdateTank();
	void RotateTank(float dt);

	void TakeDamage();
	bool IsDead();

	bool IsIn(XMFLOAT3 pos);
	void Shooting(float dt);

	void ResetPos();

	XMFLOAT3* GetPos() { return &m_pEntityTurret->transform.pos; }
	XMFLOAT3* GetCanon() { return &m_pEntityCanon->transform.pos; }
};
