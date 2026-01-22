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


private:
	inline static App* s_pApp = nullptr;

	// Ressources
	cpu_mesh m_meshObstacle;
	cpu_material m_materialObstacle;
	cpu_mesh m_meshMap;
	cpu_material m_materialMap;


	// 3D
	Tank* pTank;
	float mAngle = 0.f;

	// Map
	cpu_entity* m_pBloc;
	
	float size = 100.0f;
	cpu_entity* m_pMap1;
	cpu_entity* m_pMap2;
	cpu_entity* m_pMap3;
	cpu_entity* m_pMap4;
	cpu_entity* m_pMap5;
	cpu_entity* m_pMap6;
	cpu_entity* m_pMap7;
	cpu_entity* m_pMap8;
	cpu_entity* m_pMap9;
	cpu_entity* m_pMap10;
	cpu_entity* m_pMap11;
	cpu_entity* m_pMap12;
	cpu_entity* m_pMap13;
	cpu_entity* m_pMap14;
	cpu_entity* m_pMap15;
	cpu_entity* m_pMap16;
	cpu_entity* m_pMap17;
	cpu_entity* m_pMap18;
	cpu_entity* m_pMap19;
	cpu_entity* m_pMap20;
	cpu_entity* m_pMap21;
	cpu_entity* m_pMap22;
	cpu_entity* m_pMap23;
	cpu_entity* m_pMap24;
	cpu_entity* m_pMap25;
	cpu_entity* m_pMap26;
	cpu_entity* m_pMap27;
	cpu_entity* m_pMap28;
	cpu_entity* m_pMap29;
	cpu_entity* m_pMap30;
	cpu_entity* m_pMap31;
	cpu_entity* m_pMap32;
	cpu_entity* m_pMap33;
	cpu_entity* m_pMap34;
	cpu_entity* m_pMap35;
	cpu_entity* m_pMap36;
	cpu_entity* m_pMap37;
	cpu_entity* m_pMap38;
	cpu_entity* m_pMap39;
	cpu_entity* m_pMap40;
	cpu_entity* m_pMap41;
	cpu_entity* m_pMap42;
	cpu_entity* m_pMap43;
	cpu_entity* m_pMap44;
	cpu_entity* m_pMap45;
	cpu_entity* m_pMap46;
	cpu_entity* m_pMap47;
	cpu_entity* m_pMap48;
	cpu_entity* m_pMap49;
	cpu_entity* m_pMap50;
	cpu_entity* m_pMap51;
	cpu_entity* m_pMap52;
	cpu_entity* m_pMap53;
	cpu_entity* m_pMap54;
	cpu_entity* m_pMap55;
	cpu_entity* m_pMap56;
	cpu_entity* m_pMap57;
	cpu_entity* m_pMap58;
	cpu_entity* m_pMap59;
	cpu_entity* m_pMap60;
	cpu_entity* m_pMap61;
	cpu_entity* m_pMap62;
	cpu_entity* m_pMap63;
	cpu_entity* m_pMap64;
	cpu_entity* m_pMap65;
	cpu_entity* m_pMap66;
	cpu_entity* m_pMap67;
	cpu_entity* m_pMap68;
	cpu_entity* m_pMap69;
	cpu_entity* m_pMap70;
	cpu_entity* m_pMap71;
	cpu_entity* m_pMap72;
	cpu_entity* m_pMap73;
	cpu_entity* m_pMap74;
	cpu_entity* m_pMap75;
	cpu_entity* m_pMap76;
	cpu_entity* m_pMap77;
	cpu_entity* m_pMap78;
	cpu_entity* m_pMap79;
	cpu_entity* m_pMap80;
	cpu_entity* m_pMap81;
	cpu_entity* m_pMap82;
	cpu_entity* m_pMap83;
	cpu_entity* m_pMap84;
	cpu_entity* m_pMap85;
	cpu_entity* m_pMap86;
	cpu_entity* m_pMap87;
	cpu_entity* m_pMap88;
	cpu_entity* m_pMap89;
	cpu_entity* m_pMap90;
	cpu_entity* m_pMap91;
	cpu_entity* m_pMap92;
	cpu_entity* m_pMap93;
	cpu_entity* m_pMap94;
	cpu_entity* m_pMap95;
	cpu_entity* m_pMap96;
	cpu_entity* m_pMap97;
	cpu_entity* m_pMap98;
	cpu_entity* m_pMap99;
	cpu_entity* m_pMap100;
};
