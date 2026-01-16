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
	pTank = new Tank;
	pTank->DrawTank();

	// Camera
	XMFLOAT3* pos = pTank->GetPos();

	cpuEngine.GetCamera()->transform.SetPosition(pos->x, pos->y + 5.0f, pos->z - 13.0f);
}

void App::OnUpdate()
{
	// YOUR CODE HERE
	 
	// DeltaTime
	float dt = cpuTime.delta;

	// 3D
	pTank->UpdateTank();
	
	// Camera
	//if (cpuInput.IsKey('H'))
	//	cpuEngine.GetCamera()->transform.pos.x -= 5.f * dt;
	//if (cpuInput.IsKey('K'))
	//	cpuEngine.GetCamera()->transform.pos.x += 5.f * dt;
	//if (cpuInput.IsKey('J'))
	//	cpuEngine.GetCamera()->transform.pos.z -= 5.f * dt;
	//if (cpuInput.IsKey('U'))
	//	cpuEngine.GetCamera()->transform.pos.z += 5.f * dt;
	//if (cpuInput.IsKey(VK_SHIFT))
	//	cpuEngine.GetCamera()->transform.pos.y -= 5.f * dt;
	//if (cpuInput.IsKey(VK_SPACE))
	//	cpuEngine.GetCamera()->transform.pos.y += 5.f * dt;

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
