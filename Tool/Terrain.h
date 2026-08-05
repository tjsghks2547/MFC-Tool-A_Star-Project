#pragma once

#include "Include.h"

class CToolView;
class CTerrain
{
public:
	CTerrain();
	~CTerrain();

public:
	void		Set_MainView(CToolView* pMainView) { m_MainView = pMainView; }
	vector<TILE*>&		Get_VecTile() { return m_vecTile; }
public:
	HRESULT		Initialize();
	void		Update();
	void		Render();
	void		Mini_Render();
	void		Release();

public:
	void		Tile_Change(const D3DXVECTOR3& vPos, const int& iDrawID);
	int			Get_TileIndex(const D3DXVECTOR3& vPos);
	bool		Picking(const D3DXVECTOR3& vPos, const int& iIndex);
	bool		Picking_Dot(const D3DXVECTOR3& vPos, const int& iIndex);

private:
	void		Set_Ratio(D3DXMATRIX* pOut, float fX, float fY);


private:
	vector<TILE*>		m_vecTile;
	CToolView*			m_MainView;
	
public:
	CString				m_wStrBackgroundKey;

};

// 미니맵 출력 : 600장 모두 출력 가능한 미니맵 상태 구현하기
// 마우스 피킹에 따른 타일 변화도 같이 연동되어야 함

// CMainFrame*		pMainFrm = (CMainFrame*)AfxGetMainWnd();
// CSplitterWnd 멤버 함수 중, GetPane(행, 열)