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
	m_meshMap.CreatePlane(100.0f, 100.0f, cpu::ToColor(128, 200, 128));
	m_materialMap.color = cpu::ToColor(255, 255, 255);
	m_pMap = cpuEngine.CreateEntity();
	m_pMap->pMesh = &m_meshMap;
	m_pMap->pMaterial = &m_materialMap;
	m_pMap->transform.pos = { 50.0f, 0.0f, 50.0f };
	m_pMap->transform.AddYPR(0.0f, XM_PI / 2);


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
