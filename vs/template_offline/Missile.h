#pragma once

class Tank;

class Missile
{
	cpu_entity* m_pEntity;

	cpu_material mMaterial;

public:
	Missile();
	~Missile();

	void CreateMissile();
	void DestroyMissile();

	void UpdateMissile();

	void SetPosition(XMFLOAT3 pos);

};

