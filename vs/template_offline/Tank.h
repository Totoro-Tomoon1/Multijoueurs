#pragma once
#include "pch.h"
#include "Missile.h"

class Tank
{
	cpu_entity* m_pEntityWheels;
	cpu_entity* m_pEntityTurret;
	cpu_entity* m_pEntityCanon;
	cpu_entity* m_pFire;

	std::vector<cpu_entity*> m_pEntitys;

	cpu_camera* m_pCamera;

	cpu_sprite* m_pSprite;

	// Ressources
	cpu_mesh m_meshWheels;
	cpu_mesh m_meshTurret;
	cpu_mesh m_meshCanon;
	cpu_material m_materialWheels;
	cpu_material m_materialTurret;
	cpu_material m_materialCanon;

	XMFLOAT3 m_color = cpu::ToColor(200, 50, 50);	// mettre en aleatoire et garder pour le respawn sur un .txt

	// variables
	XMFLOAT3 pos;

	int mLife = 50.0f;
	int mMaxLife = 50.0f;

	float mSpeed = 1.5f;
	float mAngleLR = 0.0f;
	float mTankLR = 0.0f;
	float mAngleUD = 0.0f;
	float mEcartWT = 0.0f;
	float mEcartTC = 0.0f;

public:
	Tank();
	~Tank();

	void CreateTank();
	void DestroyTank();


	void UpdateTank();
	void RotateTank(float dt);

	std::vector<cpu_entity*> GetEntitys() { return m_pEntitys; }
	XMFLOAT3* GetPos() { return &m_pEntityTurret->transform.pos; }
	XMFLOAT3* GetCanon() { return &m_pEntityCanon->transform.pos; }
};
