#include "stdafx.h"
#include "CPlayer.h"
#include "Device.h"
#include "TextureMgr.h"
#include "CAstarMgr.h"
#include "TimeMgr.h"
#include "SceneMgr.h"

CPlayer::CPlayer()
	:m_vPos{0.f,0.f,0.f}
{
}

CPlayer::~CPlayer()
{

	Release();
}

HRESULT CPlayer::Initialize(void)
{
	/*if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Texture/Stage/Player/Walk/Down/Maximin_Down_Walk0.png", TEX_SINGLE, L"Player", L"Walk_Down", 0)))
	{

		MessageBox(g_hWnd,L"Tile Texture Failed",NULL,MB_OK);
		return E_FAIL;
	}*/



	m_tInfo.vPos = { 500.f, 500.f, 0.f };
	m_wstrObjKey = L"Walk";
	m_wstrStateKey = L"Down";

	m_tFrame = { 0.f, 10.f };

	return S_OK;
}

int CPlayer::Update(void)
{

	D3DXMATRIX	matScale, matTrans;


	D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
	D3DXMatrixTranslation(&matTrans,
		m_tInfo.vPos.x + m_vScroll.x,
		m_tInfo.vPos.y + m_vScroll.y, 0.f);

	m_tInfo.matWorld = matScale * matTrans;

	Move_Astar();

	//=============================================
	//if(GetAsyncKeyState(VK_LBUTTON))
	//{
	//	m_vPos.x = Get_Mouse().x;
	//	m_vPos.y = Get_Mouse().y;
	//}
	return 0;
}

void CPlayer::Late_Update(void)
{
	if (GetAsyncKeyState(VK_LBUTTON) & 0x8000)
	{
		CAstarMgr::Get_Instance()->Start_Astar(m_tInfo.vPos, ::Get_Mouse() - CObj::m_vScroll);
	}

	CObj::Move_Frame();
}

void CPlayer::Render(void)
{

	CDevice::Get_Instance()->Get_Sprite()->SetTransform(&m_tInfo.matWorld);

	const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(m_wstrObjKey.c_str(),
		m_wstrStateKey.c_str(), (int)m_tFrame.fFrame);

	float	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
	float	fCenterY = pTexInfo->tImgInfo.Height / 2.f;

	CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
		nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f),
		nullptr,
		D3DCOLOR_ARGB(255, 255, 255, 255));

	//D3DXMATRIX matWorld, matScale, matTrans;
	//
	//TCHAR	szBuf[MIN_STR] = L"";
	//int		iIndex(0);
	//
	//D3DXMatrixIdentity(&matWorld);
	//D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
	//D3DXMatrixTranslation(&matTrans,
	//	m_vPos.x, m_vPos.y, 0.f);
	//
	//matWorld = matScale * matTrans; 
	//
	//CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);
	//
	//const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(m_wstrObjKey.c_str(), m_wstrStateKey.c_str(), (int)m_tFrame.fFrame);
	//
	//float  fCenterX = pTexInfo->tImgInfo.Width / 2.f;
	//float  fCenterY = pTexInfo->tImgInfo.Height / 2.f;
	//
	//CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture
	//	, nullptr
	//	, &D3DXVECTOR3(fCenterX, fCenterY, 0.f)
	//	, nullptr
	//	, D3DCOLOR_ARGB(255, 255, 255, 255));

	
}

void CPlayer::Release(void)
{
}


void CPlayer::Move_Astar()
{
	list<TILE*>& BestList = CAstarMgr::Get_Instance()->GetBestList();

	if (!BestList.empty())
	{


		D3DXVECTOR3	vDir = BestList.front()->vPos - m_tInfo.vPos;

		float	fDistance = D3DXVec3Length(&vDir);

		D3DXVec3Normalize(&vDir, &vDir);

		m_tInfo.vPos += vDir * 300.f * CTimeMgr::Get_Instance()->Get_TimeDelta();

		//포탈 구현하기하.. 
		if (BestList.front()->byDrawID == 2)
		{
			//여기서 Scene 전환하면 될듯 
			int a = 4; 
			//Safe_Delete<CScene*>(m_pScene);
			//CSceneMgr::Get_Instance()->Release_SceneMgr(CSceneMgr::STAGE);
			CSceneMgr::Get_Instance()->Change_SceneMgr(CSceneMgr::STAGE2);

		}


		if (3.f >= fDistance)
			BestList.pop_front();

		
	}

}
