#pragma once
#include "Tank.h"

class App
{
public:
	App();
	virtual ~App();

	static App& GetInstance() { return *s_pApp; }

	void OnStart();
	void OnUpdate();
	void OnExit();
	void OnRender(int pass);

	static void MyPixelShader(cpu_ps_io& io);

	cpu_mesh meshMissile;

	float mCameraZ;

private:
	inline static App* s_pApp = nullptr;

	// Ressources
	cpu_mesh m_meshObstacle;
	cpu_material m_materialObstacle;
	cpu_mesh m_meshMap;
	cpu_material m_materialMap;
	XMFLOAT3 m_colorMap = cpu::ToColor(128, 200, 128);


	// 3D
	Tank* pTank;
	float mAngle = 0.f;

	// Map
	cpu_entity* m_pBloc;
	
	float mSize = 15.0f;
};
