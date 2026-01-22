#include "pch.h"

App::App()
{
	s_pApp = this;
	CPU_CALLBACK_START(OnStart);
	CPU_CALLBACK_UPDATE(OnUpdate);
	CPU_CALLBACK_EXIT(OnExit);
	CPU_CALLBACK_RENDER(OnRender);
}

App::~App()
{
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void App::OnStart()
{
	// YOUR CODE HERE
	
	m_meshObstacle.CreateCube(5.f);
	m_materialObstacle.color = cpu::ToColor(128, 128, 128);
	m_pBloc = cpuEngine.CreateEntity();
	m_pBloc->pMesh = &m_meshObstacle;
	m_pBloc->pMaterial = &m_materialObstacle;
	m_pBloc->transform.pos = { 10.f, 5.0f, 50.f};

	// Map
	m_meshMap.CreatePlane(size, size, cpu::ToColor(128, 200, 128));
	m_materialMap.color = cpu::ToColor(255, 255, 255);

	m_pMap1 = cpuEngine.CreateEntity();
	m_pMap1->pMesh = &m_meshMap;
	m_pMap1->pMaterial = &m_materialMap;
	m_pMap1->transform.pos = { (size / 2), 0.0f, (size / 2) };
	m_pMap1->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap2 = cpuEngine.CreateEntity();
	m_pMap2->pMesh = &m_meshMap;
	m_pMap2->pMaterial = &m_materialMap;
	m_pMap2->transform.pos = { size - (size / 2), 0.0f, (size / 2) };
	m_pMap2->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap3 = cpuEngine.CreateEntity();
	m_pMap3->pMesh = &m_meshMap;
	m_pMap3->pMaterial = &m_materialMap;
	m_pMap3->transform.pos = { (size / 2), 0.0f, size - (size / 2) };
	m_pMap3->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap4 = cpuEngine.CreateEntity();
	m_pMap4->pMesh = &m_meshMap;
	m_pMap4->pMaterial = &m_materialMap;
	m_pMap4->transform.pos = { (size / 2) - size * 2, 0.0f, (size / 2) - size };
	m_pMap4->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap5 = cpuEngine.CreateEntity();
	m_pMap5->pMesh = &m_meshMap;
	m_pMap5->pMaterial = &m_materialMap;
	m_pMap5->transform.pos = { (size / 2) - size, 0.0f, (size / 2) - size * 2};
	m_pMap5->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap6 = cpuEngine.CreateEntity();
	m_pMap6->pMesh = &m_meshMap;
	m_pMap6->pMaterial = &m_materialMap;
	m_pMap6->transform.pos = { (size / 2), 0.0f, (size / 2) - size};
	m_pMap6->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap7 = cpuEngine.CreateEntity();
	m_pMap7->pMesh = &m_meshMap;
	m_pMap7->pMaterial = &m_materialMap;
	m_pMap7->transform.pos = { (size / 2) - size, 0.0f, (size / 2) };
	m_pMap7->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap8 = cpuEngine.CreateEntity();
	m_pMap8->pMesh = &m_meshMap;
	m_pMap8->pMaterial = &m_materialMap;
	m_pMap8->transform.pos = { (size / 2) - size * 2, 0.0f, (size / 2) };
	m_pMap8->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap9 = cpuEngine.CreateEntity();
	m_pMap9->pMesh = &m_meshMap;
	m_pMap9->pMaterial = &m_materialMap;
	m_pMap9->transform.pos = { (size / 2), 0.0f, (size / 2) - size * 2 };
	m_pMap9->transform.AddYPR(0.0f, XM_PI / 2);

	m_pMap10 = cpuEngine.CreateEntity();
	m_pMap10->pMesh = &m_meshMap;
	m_pMap10->pMaterial = &m_materialMap;
	m_pMap10->transform.pos = { (size / 2) - size * 2, 0.0f, (size / 2) - size * 2 };
	m_pMap10->transform.AddYPR(0.0f, XM_PI / 2);

	// 3D
	pTank = new Tank;
	pTank->CreateTank();

	// Camera
	XMFLOAT3* pos = pTank->GetPos();

	cpuEngine.GetCamera()->transform.SetPosition(pos->x, pos->y + 5.0f, pos->z - 13.0f);

	//Ressource
	meshMissile.CreateSphere(0.5f, 12, 12, cpu::ToColor(0, 0, 0));
}

void App::OnUpdate()
{
	// YOUR CODE HERE
	 
	// DeltaTime
	float dt = cpuTime.delta;

	// 3D
	pTank->UpdateTank();
}

void App::OnExit()
{
	// YOUR CODE HERE
}

void App::OnRender(int pass)
{
	// YOUR CODE HERE
}

void App::MyPixelShader(cpu_ps_io& io)
{
	// YOUR CODE HERE
	io.color = io.p.color;
}
