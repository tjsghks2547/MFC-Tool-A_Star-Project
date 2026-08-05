#pragma once
#include "Obj.h"
class CMyTerrain2 : public CObj
{
public:
	CMyTerrain2();
	virtual ~CMyTerrain2();

public:

	vector<TILE*>& GetVecTile() { return m_vecTile; }
	vector<list<TILE*>>& GetVecAdj() { return m_vecAdj; }

public:
	virtual HRESULT Initialize(void) override;
	virtual int Update(void) override;
	virtual void Late_Update(void) override;
	virtual void Render(void) override;
	virtual void Release(void) override;

private:
	HRESULT		Load_Tile(const TCHAR* pTilePath);
	HRESULT     Ready_Adj();

private:
	vector<BGOBJECT*>	m_vBgObj;
	vector<TILE*>		m_vecTile;
	vector<OBJECT*>		m_vecObj;

	vector<list<TILE*>>  m_vecAdj;
};

