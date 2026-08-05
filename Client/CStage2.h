#pragma once
#include "Scene.h"
#include "Include.h"


class CStage2 : public CScene
{

public:

	CStage2();
	virtual ~CStage2();

public:
	virtual HRESULT Ready_Scene() override;
	virtual void Update_Scene() override;
	virtual void Late_Update_Scene() override;
	virtual void Render_Scene() override;
	virtual void Release_Scene() override;


};

