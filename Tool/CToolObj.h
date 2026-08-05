#pragma once
#include "Include.h"


class CToolObj
{



public:
	CToolObj();
	virtual ~CToolObj();

public:
	
	void Init();
	void Update();
	void Render();
	void MiniRender();
	void Release();

	void LButtonClick();

private:
	void Set_Ratio(D3DXMATRIX* pOut, float fX, float fY);

public:
	vector<OBJECT*>	   m_vObjectlist;
	vector<BGOBJECT*>   m_vBgObjectlist;
	D3DXMATRIX		   m_vPos;
	D3DXMATRIX		   m_WorldMatirx;

	
};

