#pragma once
#include "Missile.h"

class Tank
{
	cpu_entity* m_pEntity;

	// Ressources
	cpu_mesh m_mesh;
	cpu_material m_material;
	XMFLOAT3 m_color = cpu::ToColor(128, 128, 128);

	std::vector<Missile*> m_vMissile;


public:
	Tank();
	~Tank();

	void CreateTank();
	void DestroyTank();

	void DrawTank();

	void UpdateTank();

	cpu_entity* GetTankEntity() { return m_pEntity; }
};

