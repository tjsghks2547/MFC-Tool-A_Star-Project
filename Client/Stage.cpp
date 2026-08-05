#include "stdafx.h"
#include "Stage.h"
#include "TextureMgr.h"
#include "ObjMgr.h"
#include "MyTerrain.h"
#include "CPlayer.h"


CStage::CStage()
{
}

CStage::~CStage()
{
	Release_Scene();
}

HRESULT CStage::Ready_Scene()
{
	//if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(
	//	L"../Texture/Stage/Terrain/Tile/Tile%d.png", 
	//	TEX_MULTI, L"Terrain", L"Tile", 36)))
	//{
	//	ERR_MSG(L"Tile Img Insert Failed");
	//	return E_FAIL;
	//}	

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







	CObj*	pObj = new CMyTerrain;

	if (nullptr == pObj)
		return E_FAIL;

	pObj->Initialize();
	CObjMgr::Get_Instance()->Add_Object(CObjMgr::TERRAIN, pObj);

	// 플레이어
	CObj* pPlayer = new CPlayer;
	if (nullptr == pObj)
		return E_FAIL;
	
	pPlayer->Initialize();
	
	CObjMgr::Get_Instance()->Add_Object(CObjMgr::PLAYER, pPlayer);
	

	
	return S_OK;
}

void CStage::Update_Scene()
{
	CObjMgr::Get_Instance()->Update();
}

void CStage::Late_Update_Scene()
{
	CObjMgr::Get_Instance()->Late_Update();
}

void CStage::Render_Scene()
{
	CObjMgr::Get_Instance()->Render();
}

void CStage::Release_Scene()
{
}
