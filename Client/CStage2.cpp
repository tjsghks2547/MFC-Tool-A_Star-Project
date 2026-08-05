#include "stdafx.h"
#include "CStage2.h"
#include "TextureMgr.h"
#include "ObjMgr.h"
#include "CMyTerrain2.h"
#include "CPlayer.h"


CStage2::CStage2()
{
}

CStage2::~CStage2()
{
    Release_Scene();
}

HRESULT CStage2::Ready_Scene()
{
	if (FAILED(CTextureMgr::Get_Instance()->Read_ImgPath(L"../Data/ImgPath.txt")))
	{
		ERR_MSG(L"ImgPathInsert Failed");
		return E_FAIL;
	}


	//client 여기서부터 다시 하기 
	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/BossRoom.png", TEX_SINGLE, L"BossRoom")))
	{
		ERR_MSG(L"BossRoom Texture Failed");
		return E_FAIL;
	}

	// 이 부분 수정해야함 
	CObj* pObj = new CMyTerrain2;
	
	if (nullptr == pObj)
		return E_FAIL;
	
	pObj->Initialize();
	CObjMgr::Get_Instance()->Add_Object(CObjMgr::TERRAIN, pObj);

	// 플레이어
	//CObj* pPlayer = new CPlayer;
	//if (nullptr == pPlayer)
	//	return E_FAIL;
	//
	//pPlayer->Initialize();
	//
	//CObjMgr::Get_Instance()->Add_Object(CObjMgr::PLAYER, pPlayer);

    return S_OK;
}

void CStage2::Update_Scene()
{
	CObjMgr::Get_Instance()->Update();
}

void CStage2::Late_Update_Scene()
{
	CObjMgr::Get_Instance()->Late_Update();
}

void CStage2::Render_Scene()
{
	CObjMgr::Get_Instance()->Render();
}

void CStage2::Release_Scene()
{
}
