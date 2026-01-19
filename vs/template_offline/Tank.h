#pragma once
#include "pch.h"
#include "Missile.h"

class Tank
{
	cpu_entity* m_pEntityWheels;
	cpu_entity* m_pEntityTurret;
	cpu_entity* m_pEntityCanon;

	std::vector<cpu_entity*> m_pEntitys;

	cpu_camera* m_pCamera;

	// Ressources
	cpu_mesh m_meshWheels;
	cpu_mesh m_meshTurret;
	cpu_mesh m_meshCanon;
	cpu_material m_materialWheels;
	cpu_material m_materialTurret;
	cpu_material m_materialCanon;

	XMFLOAT3 m_color = cpu::ToColor(200, 50, 50);		// mettre en aleatoire et garder pour le respawn sur un .txt

	std::vector<Missile*> m_vMissile;

	// variables
	XMFLOAT3 pos;
	float mAngle = 0.f;
	float mEcartWT;
	float mEcartTC;

public:
	Tank();
	~Tank();

	void CreateTank();
	void DestroyTank();

	void DrawTank();

	void UpdateTank();
	void RotateTank(float dt);

	cpu_entity* GetTankEntity() { return m_pEntityWheels; }
	std::vector<cpu_entity*> GetEntitys() { return m_pEntitys; }
	XMFLOAT3* GetPos() { return &m_pEntityTurret->transform.pos; }
};
