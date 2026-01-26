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
	m_meshMap.CreatePlane(mSize, mSize, m_colorMap);
	m_materialMap.color = m_colorMap;

	int width = 15;
	int length = 15;

	//for (int i = -width; i < width; i++)
	{
		//for (int j = -length; j < length; j++)
		{
			//cpu_entity* floor = cpuEngine.CreateEntity();
			//floor->pMesh = &m_meshMap;
			//floor->pMaterial = &m_materialMap;
			//floor->transform.pos = { mSize + (mSize * i), 0.f, mSize + (mSize * j) };
			//floor->transform.AddYPR(0.f, XM_PI / 2);
		}
	}

	// 3D
	pTank = new Tank;
	pTank->CreateTank();

	// Camera
	mCameraZ = -25.0f;

	XMFLOAT3* pos = pTank->GetPos();

	cpuEngine.GetCamera()->transform.SetPosition(pos->x, pos->y + 5.0f, pos->z + mCameraZ);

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
