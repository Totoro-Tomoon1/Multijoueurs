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
	
	m_mesh.CreateSphere(5.f);
	m_material.color = cpu::ToColor(255, 255, 255);
	m_pBloc = cpuEngine.CreateEntity();
	m_pBloc->pMesh = &m_mesh;
	m_pBloc->pMaterial = &m_material;
	m_pBloc->transform.pos = { 0.f, 0.f, 20.f };


	// 3D
	tank = new Tank;
	tank->DrawTank();

	// Camera
	cpuEngine.GetCamera()->transform.pos.z = -50.0f;
}

void App::OnUpdate()
{
	// YOUR CODE HERE
	 
	// DeltaTime
	float dt = cpuTime.delta;

	// 3D
	tank->UpdateTank();


	// Camera
	cpuEngine.GetCamera()->transform.SetPosition(	tank->GetTankEntity()->transform.pos.x + (tank->GetTankEntity()->transform.sca.x * 0.5f), 
													tank->GetTankEntity()->transform.pos.y + (tank->GetTankEntity()->transform.sca.y + 5.f), 
													tank->GetTankEntity()->transform.pos.z/* - 5.f*/);
	
	// Camera
	if (cpuInput.IsKey('H'))
		cpuEngine.GetCamera()->transform.pos.x -= 5.f * dt;
	if (cpuInput.IsKey('K'))
		cpuEngine.GetCamera()->transform.pos.x += 5.f * dt;
	if (cpuInput.IsKey('J'))
		cpuEngine.GetCamera()->transform.pos.z -= 5.f * dt;
	if (cpuInput.IsKey('U'))
		cpuEngine.GetCamera()->transform.pos.z += 5.f * dt;
	if (cpuInput.IsKey(VK_LSHIFT))
		cpuEngine.GetCamera()->transform.pos.y -= 5.f * dt;
	if (cpuInput.IsKey(VK_SPACE))
		cpuEngine.GetCamera()->transform.pos.y += 5.f * dt;
	//rotation
	if (cpuInput.IsKey(VK_LEFT))
		cpuEngine.GetCamera()->transform.AddYPR(-1.f * dt);
	if (cpuInput.IsKey(VK_RIGHT))
		cpuEngine.GetCamera()->transform.AddYPR(1.f * dt);
	if (cpuInput.IsKey(VK_UP))
		cpuEngine.GetCamera()->transform.AddXPR(-1.f * dt);
	if (cpuInput.IsKey(VK_DOWN))
		cpuEngine.GetCamera()->transform.AddXPR(1.f * dt);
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
