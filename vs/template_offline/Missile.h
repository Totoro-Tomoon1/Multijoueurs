#pragma once

class Tank;

class Missile
{
	cpu_entity* m_pEntity;

	cpu_material mMaterial;

	cpu_fsm<Missile>* m_pFSM;


	float speed = 150.0f;

public:
	Missile();
	~Missile();

	void DestroyMissile();

	void UpdateMissile();

	void SetPosition(XMFLOAT3 pos);
	XMFLOAT3 GetPositon();
	void SetDirectoin(XMFLOAT3 dir);
	XMFLOAT3 GetDirection();


};

struct StateMissileGlobal
{
	void OnEnter(Missile& cur, int from) {};
	void OnExecute(Missile& cur);
	void OnExit(Missile& cur, int to) {};
};