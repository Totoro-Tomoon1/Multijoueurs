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

	//UI
	cpu_texture m_texture;

private:
	inline static App* s_pApp = nullptr;

	// Ressources
	cpu_mesh m_mesh;
	cpu_material m_material;


	// 3D
	Tank* pTank;
	float mAngle = 0.f;

	cpu_entity* m_pBloc;
};
