#include "stdafx.h"
#include "Terrain.h"

#include "Device.h"
#include "TextureMgr.h"
#include "ToolView.h"
#include "MainFrm.h"
#include "MyForm.h"
#include "CMapTool.h"

CTerrain::CTerrain()
{
	m_vecTile.reserve(TILEX * TILEY);
	m_wStrBackgroundKey = L"";
}


CTerrain::~CTerrain()
{
	Release();
}

HRESULT CTerrain::Initialize()
{

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Texture/Stage/Tile/Tile%d.png", TEX_MULTI, L"Terrain", L"Tile", 4)))
	{
		AfxMessageBox(L"Tile Texture Failed");
		return E_FAIL;
	}

	//맵들 추가 

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/BossRoom.png", TEX_SINGLE, L"BossRoom")))
	{
		AfxMessageBox(L"BossRoom Texture Failed");
		return E_FAIL;
	}

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/Dungeon.png", TEX_SINGLE, L"Dungeon")))
	{
		AfxMessageBox(L"Dungeon Texture Failed");
		return E_FAIL;
	}

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/Field.png", TEX_SINGLE, L"Field")))
	{
		AfxMessageBox(L"Field Texture Failed");
		return E_FAIL;
	}

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/House.png", TEX_SINGLE, L"House")))
	{
		AfxMessageBox(L"House Texture Failed");
		return E_FAIL;
	}


	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/Smithy.png", TEX_SINGLE, L"Smithy")))
	{
		AfxMessageBox(L"Smithy Texture Failed");
		return E_FAIL;
	}

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/Smithy2.png", TEX_SINGLE, L"Smithy2")))
	{
		AfxMessageBox(L"Smithy2 Texture Failed");
		return E_FAIL;
	}

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/Store.png", TEX_SINGLE, L"Store")))
	{
		AfxMessageBox(L"Store Texture Failed");
		return E_FAIL;
	}

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/Town.png", TEX_SINGLE, L"Town")))
	{
		AfxMessageBox(L"Town Texture Failed");
		return E_FAIL;
	}

	if (FAILED(CTextureMgr::Get_Instance()->Insert_Texture(L"../Map/Town2.png", TEX_SINGLE, L"Town2")))
	{
		AfxMessageBox(L"Town2 Texture Failed");
		return E_FAIL;
	}



	//for (int i = 0; i < TILEY; ++i)
	//{
	//	for (int j = 0; j < TILEX; ++j)
	//	{
	//		TILE*	pTile = new TILE;
	//
	//		float	fX = (TILECX * j) + (i % 2) * (TILECX / 2.f);
	//		float	fY = (TILECY / 2.f) * i;
	//
	//		pTile->vPos = { fX, fY, 0.f };
	//		pTile->vSize = { (float)TILECX, (float)TILECY };
	//		pTile->byOption = 0;
	//		pTile->byDrawID = 0;
	//
	//		m_vecTile.push_back(pTile);
	//	}
	//}

	return S_OK;
}

void CTerrain::Update()
{
	//초기화 시키기 업데이트 하기전에. 
	Release();

	

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CMyForm* pMyForm = dynamic_cast<CMyForm*>(pMainFrm->m_SecondSplitter.GetPane(1, 0));

	
	CMapTool* pMapTool = &pMyForm->m_MapTool;

	for (int i = 0; i < pMapTool->m_iTileY; ++i)
	{
		for (int j = 0; j < pMapTool->m_iTileX; ++j)
		{
			TILE* pTile = new TILE;

			float	fX = (TILECX * j) + (i % 2) * (TILECX / 2.f);
			float	fY = (TILECY / 2.f) * i;

			pTile->vPos = { fX, fY, 0.f };
			pTile->vSize = { TILECX, TILECY };
			pTile->byOption = 0;
			pTile->byDrawID = 0;

			pTile->iIndex = i * pMapTool->m_iTileX + j;
			pTile->iParentIdx = 0;

			m_vecTile.push_back(pTile);
		}
	}


}

void CTerrain::Render()
{
	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));


	D3DXMATRIX		matWorld, matScale, matTrans;

	TCHAR	szBuf[MIN_STR] = L"";
	int		iIndex(0);


	if (!m_wStrBackgroundKey.IsEmpty())
	{

		int a = 4;

		D3DXMatrixIdentity(&matWorld);
		D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
		D3DXMatrixTranslation(&matTrans,
			-m_MainView->GetScrollPos(0),
			-m_MainView->GetScrollPos(1), 0.f);

		matWorld = matScale * matTrans;

		RECT	rc{};

		// GetClientRect : 클라이언트 영역에 해당하는 RECT 정보를 얻어오는 함수
		GetClientRect(m_MainView->m_hWnd, &rc);

		float	fRatioX = WINCX / float(rc.right - rc.left);
		float	fRatioY = WINCY / float(rc.bottom - rc.top);

		Set_Ratio(&matWorld, fRatioX, fRatioY);

		CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

		const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(m_wStrBackgroundKey);

		CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
			nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
			nullptr,
			nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
			D3DCOLOR_ARGB(255, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지
	}

	
	if(pToolView->m_bTerrianRender)
	{
		for (auto pTile : m_vecTile)
		{
			D3DXMatrixIdentity(&matWorld);
			D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
			D3DXMatrixTranslation(&matTrans,
				pTile->vPos.x - m_MainView->GetScrollPos(0),
				pTile->vPos.y - m_MainView->GetScrollPos(1), 0.f);

			matWorld = matScale * matTrans;

			RECT	rc{};

			// GetClientRect : 클라이언트 영역에 해당하는 RECT 정보를 얻어오는 함수
			GetClientRect(m_MainView->m_hWnd, &rc);

			float	fRatioX = WINCX / float(rc.right - rc.left);
			float	fRatioY = WINCY / float(rc.bottom - rc.top);

			Set_Ratio(&matWorld, fRatioX, fRatioY);

			CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

			const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(L"Terrain", L"Tile", pTile->byDrawID);

			float	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
			float	fCenterY = pTexInfo->tImgInfo.Height / 2.f;

			CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
				nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
				&D3DXVECTOR3(fCenterX, fCenterY, 0.f), // 출력할 이미지의 중심 좌표, VEC3주소, NULL 인 경우 0, 0이 중심 좌표
				nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
				D3DCOLOR_ARGB(255, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지


			//////////////타일 인덱스 출력//////////////////B 

			//swprintf_s(szBuf, L"%d", iIndex);

			//D3DXMATRIX	matTrans2;
			//D3DXMatrixTranslation(&matTrans2, 100.f, 100.f, 0.f);
			//CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matTrans2);

			//CDevice::Get_Instance()->Get_Font()->DrawTextW(CDevice::Get_Instance()->Get_Sprite(), szBuf, lstrlen(szBuf), nullptr, 0, D3DCOLOR_ARGB(255, 255, 255, 255));
			//++iIndex;
		}
	}
	
	
}

void CTerrain::Mini_Render()
{
	D3DXMATRIX		matWorld, matScale, matTrans;

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));


	

	if (!m_wStrBackgroundKey.IsEmpty())
	{

		RECT rc{};

		GetClientRect(m_MainView->m_hWnd, &rc);

		float	CX = (rc.right - rc.left);
		float	CY = (rc.bottom - rc.top);

		const TEXINFO* pTexInfo2 = CTextureMgr::Get_Instance()->Get_Texture(m_wStrBackgroundKey);
		int i_ImgCX = pTexInfo2->tImgInfo.Width;
		int i_ImgCY = pTexInfo2->tImgInfo.Height;

		// 이제 비율 계산 
		float i_RatioCX = (float)CX / (float)i_ImgCX;
		float i_RatioCY = (float)CY / (float)i_ImgCY;


		D3DXMatrixIdentity(&matWorld);
		D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
		D3DXMatrixTranslation(&matTrans,
			0.f,
			0.f, 0.f);

		matWorld = matScale * matTrans;

		Set_Ratio(&matWorld, i_RatioCX, i_RatioCY);

		CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

		const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(m_wStrBackgroundKey);

		CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
			nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
			nullptr,
			nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
			D3DCOLOR_ARGB(255, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지

		
		if (pToolView->m_bTerrianRender)
		{
			for (auto pTile : m_vecTile)
			{
				D3DXMatrixIdentity(&matWorld);
				D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
				D3DXMatrixTranslation(&matTrans,
					pTile->vPos.x,
					pTile->vPos.y, 0.f);

				matWorld = matScale * matTrans;

				Set_Ratio(&matWorld, i_RatioCX, i_RatioCY);
				//Set_Ratio(&matWorld, 0.3f, 0.3f);

				CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

				const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(L"Terrain", L"Tile", pTile->byDrawID);

				float	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
				float	fCenterY = pTexInfo->tImgInfo.Height / 2.f;

				CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
					nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
					&D3DXVECTOR3(fCenterX, fCenterY, 0.f), // 출력할 이미지의 중심 좌표, VEC3주소, NULL 인 경우 0, 0이 중심 좌표
					nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
					D3DCOLOR_ARGB(255, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지
			}
		}
	}
}

void CTerrain::Release()
{
	for_each(m_vecTile.begin(), m_vecTile.end(), Safe_Delete<TILE*>);
	m_vecTile.clear();
}

void CTerrain::Tile_Change(const D3DXVECTOR3 & vPos, const int & iDrawID)
{
	int		iIndex = Get_TileIndex(vPos);

	if (-1 == iIndex)
		return;

	m_vecTile[iIndex]->byDrawID = iDrawID;
	if(iDrawID !=1)
	{
		m_vecTile[iIndex]->byOption = 0;
	}
	else
	{
		m_vecTile[iIndex]->byOption = 1;
	}
	
}

int CTerrain::Get_TileIndex(const D3DXVECTOR3 & vPos)
{
	for (size_t index = 0; index < m_vecTile.size(); ++index)
	{
		//if (Picking(vPos, index))
		if(Picking_Dot(vPos, index))
			return index;
	}

	return -1;
}

bool CTerrain::Picking(const D3DXVECTOR3 & vPos, const int & iIndex)
{
	// 12, 3, 6, 9
	float	fGradient[4]
	{
		(TILECY / 2.f)	/ (TILECX / 2.f) * -1.f,
		(TILECY / 2.f) / (TILECX / 2.f),
		(TILECY / 2.f) / (TILECX / 2.f) * -1.f,
		(TILECY / 2.f) / (TILECX / 2.f)
	};

	// 12, 3, 6, 9
	D3DXVECTOR3	vPoint[4]
	{
		{ m_vecTile[iIndex]->vPos.x, m_vecTile[iIndex]->vPos.y + (TILECY / 2.f), 0.f},
		{ m_vecTile[iIndex]->vPos.x + (TILECX / 2.f), m_vecTile[iIndex]->vPos.y, 0.f },
		{ m_vecTile[iIndex]->vPos.x, m_vecTile[iIndex]->vPos.y - (TILECY / 2.f), 0.f },
		{ m_vecTile[iIndex]->vPos.x - (TILECX / 2.f), m_vecTile[iIndex]->vPos.y, 0.f },
	};
	
	// y = ax + b -> b = y - ax

	float fB[4]
	{
		vPoint[0].y - fGradient[0] * vPoint[0].x, 
		vPoint[1].y - fGradient[1] * vPoint[1].x,
		vPoint[2].y - fGradient[2] * vPoint[2].x,
		vPoint[3].y - fGradient[3] * vPoint[3].x

	};

	// 0 == ax + b - y// 선 상에 놓인 점
	// 0 > ax + b - y // 선 보다 위에 있는 점
	// 0 < ax + b - y // 선 보다 아래에 있는 점

	bool	bCheck[4] { false };

	if (0 < fGradient[0] * vPos.x + fB[0] - vPos.y)
		bCheck[0] = true;

	if (0 >= fGradient[1] * vPos.x + fB[1] - vPos.y)
		bCheck[1] = true;

	if (0 >= fGradient[2] * vPos.x + fB[2] - vPos.y)
		bCheck[2] = true;

	if (0 < fGradient[3] * vPos.x + fB[3] - vPos.y)
		bCheck[3] = true;
	
	return bCheck[0] && bCheck[1] && bCheck[2] && bCheck[3];
}

bool CTerrain::Picking_Dot(const D3DXVECTOR3 & vPos, const int & iIndex)
{
	// 12, 3, 6, 9
	D3DXVECTOR3	vPoint[4]
	{
		{ m_vecTile[iIndex]->vPos.x, m_vecTile[iIndex]->vPos.y + (TILECY / 2.f), 0.f },
		{ m_vecTile[iIndex]->vPos.x + (TILECX / 2.f), m_vecTile[iIndex]->vPos.y, 0.f },
		{ m_vecTile[iIndex]->vPos.x, m_vecTile[iIndex]->vPos.y - (TILECY / 2.f), 0.f },
		{ m_vecTile[iIndex]->vPos.x - (TILECX / 2.f), m_vecTile[iIndex]->vPos.y, 0.f },
	};

	// 방향 벡터
	D3DXVECTOR3	vDir[4]
	{
		vPoint[1] - vPoint[0],
		vPoint[2] - vPoint[1],
		vPoint[3] - vPoint[2],
		vPoint[0] - vPoint[3]
	};

	// (x,y) -> (-y, x)
	D3DXVECTOR3	vNormal[4]
	{
		{ -vDir[0].y, vDir[0].x, 0.f },
		{ -vDir[1].y, vDir[1].x, 0.f },
		{ -vDir[2].y, vDir[2].x, 0.f },
		{ -vDir[3].y, vDir[3].x, 0.f }
	};

	D3DXVECTOR3		vMouseDir[4]
	{
		vPos - vPoint[0],
		vPos - vPoint[1],
		vPos - vPoint[2],
		vPos - vPoint[3]
	};

	for (int i = 0; i < 4; ++i)
	{
		D3DXVec3Normalize(&vNormal[i], &vNormal[i]);
		D3DXVec3Normalize(&vMouseDir[i], &vMouseDir[i]);
	}

	for (int i = 0; i < 4; ++i)
	{
		if (0.f < D3DXVec3Dot(&vNormal[i], &vMouseDir[i]))
			return false;
	}
	
	return true;
}

void CTerrain::Set_Ratio(D3DXMATRIX * pOut, float fX, float fY)
{
	pOut->_11 *= fX;
	pOut->_21 *= fX;
	pOut->_31 *= fX;
	pOut->_41 *= fX;

	pOut->_12 *= fY;
	pOut->_22 *= fY;
	pOut->_32 *= fY;
	pOut->_42 *= fY;
}
