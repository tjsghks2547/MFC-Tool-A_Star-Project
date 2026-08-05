#include "stdafx.h"
#include "MyTerrain.h"
#include "Device.h"
#include "TextureMgr.h"
#include "TimeMgr.h"


CMyTerrain::CMyTerrain()
{
}

CMyTerrain::~CMyTerrain()
{
	Release();
}

HRESULT CMyTerrain::Initialize(void)
{
	m_vecTile.reserve(TILEX * TILEY);

	if (FAILED(Load_Tile(L"../Data/plzplz.dat")))
	{
		return E_FAIL;
	}

	if (FAILED(Ready_Adj()))
	{
		return E_FAIL;
	}

	m_wstrObjKey = L"Terrain";
	m_wstrStateKey = L"Tile";

	return S_OK;
}

int CMyTerrain::Update(void)
{
	
	if (GetAsyncKeyState(VK_RIGHT)&0x8000)
		m_vScroll.x += 100.f * CTimeMgr::Get_Instance()->Get_TimeDelta();

	if (GetAsyncKeyState(VK_LEFT)&0x8000)
		m_vScroll.x -= 100.f * CTimeMgr::Get_Instance()->Get_TimeDelta();

	if (GetAsyncKeyState(VK_UP) & 0x8000) // 화면 위로 갈 때
		m_vScroll.y += 100.f * CTimeMgr::Get_Instance()->Get_TimeDelta();

	if (GetAsyncKeyState(VK_DOWN) & 0x8000) // 화면 아래로 갈 때 
		m_vScroll.y -= 100.f * CTimeMgr::Get_Instance()->Get_TimeDelta();
	
	//if (0.f > Get_Mouse().x)
	//	m_vScroll.x += 100.f * CTimeMgr::Get_Instance()->Get_TimeDelta();
	//
	//if (WINCX < Get_Mouse().x)
	//	m_vScroll.x -= 100.f * CTimeMgr::Get_Instance()->Get_TimeDelta();
	//
	//if (0.f > Get_Mouse().y) // 화면 위로 갈 때
	//	m_vScroll.y += 100.f * CTimeMgr::Get_Instance()->Get_TimeDelta();
	//
	//if (WINCY < Get_Mouse().y) // 화면 아래로 갈 때 
	//	m_vScroll.y -= 100.f * CTimeMgr::Get_Instance()->Get_TimeDelta();

	return 0;
}

void CMyTerrain::Late_Update(void)
{


}

void CMyTerrain::Render(void)
{
	int		iIndex(0);

	if (!m_vBgObj.empty())
	{
		for (auto& BgObj : m_vBgObj)
		{
			D3DXMATRIX		matWorld, matScale, matTrans;
	
			TCHAR	szBuf[MIN_STR] = L"";
			int		iIndex(0);
	
			D3DXMatrixIdentity(&matWorld);
			D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
			D3DXMatrixTranslation(&matTrans,
				m_vScroll.x,
				m_vScroll.y, 0.f);
	
			matWorld = matScale * matTrans;
	
			CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);
	
			const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(BgObj->wstrObjKey.c_str());
	
			float	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
			float	fCenterY = pTexInfo->tImgInfo.Height / 2.f;
	
			CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
				nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
				nullptr, // 출력할 이미지의 중심 좌표, VEC3주소, NULL 인 경우 0, 0이 중심 좌표
				nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
				D3DCOLOR_ARGB(255, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지
		}
	}
	
	


	if (!m_vecTile.empty())
	{
		for (auto pTile : m_vecTile)
		{
			D3DXMATRIX		matWorld, matScale, matTrans;

			TCHAR	szBuf[MIN_STR] = L"";
			

			D3DXMatrixIdentity(&matWorld);
			D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
			D3DXMatrixTranslation(&matTrans,
				pTile->vPos.x + m_vScroll.x,
				pTile->vPos.y + m_vScroll.y, 0.f);

			matWorld = matScale * matTrans;

			CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

			const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(L"Terrain", L"Tile", pTile->byDrawID);

			float	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
			float	fCenterY = pTexInfo->tImgInfo.Height / 2.f;

			CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
				nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
				&D3DXVECTOR3(fCenterX, fCenterY, 0.f), // 출력할 이미지의 중심 좌표, VEC3주소, NULL 인 경우 0, 0이 중심 좌표
				nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
				D3DCOLOR_ARGB(0, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지

			//swprintf_s(szBuf, L"%d", iIndex);
			//CDevice::Get_Instance()->Get_Font()->DrawTextW(CDevice::Get_Instance()->Get_Sprite(), szBuf, lstrlen(szBuf), nullptr, 0, D3DCOLOR_ARGB(255, 255, 255, 255));
			//++iIndex;
		}
	}


	if (!m_vecObj.empty())
	{
		for (auto& pObj : m_vecObj)
		{
			D3DXMATRIX		matWorld, matScale, matTrans;

			D3DXMatrixIdentity(&matWorld);
			D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
			D3DXMatrixTranslation(&matTrans,
				pObj->vPos.x + m_vScroll.x,
				pObj->vPos.y + m_vScroll.y, 0.f);

			matWorld = matScale * matTrans;

			CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

			const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(pObj->wstrObjKey.c_str(), pObj->wstrStateKey.c_str(), pObj->iCnt);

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

void CMyTerrain::Release(void)
{
	for_each(m_vecTile.begin(), m_vecTile.end(), Safe_Delete<TILE*>);
	m_vecTile.clear();
}

HRESULT CMyTerrain::Load_Tile(const TCHAR * pTilePath)
{
	//핸들 열기
	HANDLE hFile = CreateFile(pTilePath, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

	//핸들이 안열렸을시 
	if (INVALID_HANDLE_VALUE == hFile)
		return E_FAIL;

	DWORD	dwByte(0);
	DWORD   dwWritten(0);
	

	TILE*	pTile = nullptr;
	OBJECT*	pObj = nullptr;
	BGOBJECT* pBgObj = nullptr;

	int TileCount(0);
	int ObjCount(0);
	int BgObjCount(0);


	// 이거 파일 읽는 순서 중요함 
	ReadFile(hFile, &BgObjCount, sizeof(int), &dwByte, nullptr);
	ReadFile(hFile, &TileCount, sizeof(int), &dwByte, nullptr);
	ReadFile(hFile, &ObjCount, sizeof(int), &dwByte, nullptr);

	//int a = 4; 

	for(int i=0; i<BgObjCount; i++)
	{
		TCHAR		Background[MAX_PATH] = L"";
 		pBgObj = new BGOBJECT;
		ReadFile(hFile, Background, sizeof(TCHAR) * MAX_PATH, &dwByte, nullptr);
		//ReadFile(hFile, pBgObj, sizeof(BGOBJECT), &dwByte, nullptr);
		
		pBgObj->wstrObjKey = Background;

		m_vBgObj.push_back(pBgObj);
	}


	for(int i = 0; i<TileCount; i++)
	{
		pTile = new TILE;
		ReadFile(hFile, pTile, sizeof(TILE), &dwByte, nullptr);
		m_vecTile.push_back(pTile);
	}

	for (int i = 0; i < ObjCount; i++)
	{
		pObj = new OBJECT;
		ReadFile(hFile, pObj, sizeof(OBJECT), &dwByte, nullptr);
		m_vecObj.push_back(pObj);
	}

	CloseHandle(hFile);

	return S_OK;
}

HRESULT CMyTerrain::Ready_Adj()
{
	int CX(0);
	int CY(0);
	// 일단 맵 크기 구하기 
	// 
	if (!m_vBgObj.empty())
	{
		for (auto& BgObj : m_vBgObj)
		{
			const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(BgObj->wstrObjKey.c_str());

			CX = pTexInfo->tImgInfo.Width / TILECX; //타일 열 수 
			CY = pTexInfo->tImgInfo.Height / (TILECY/2); // 타일 행 수 
		}
	}


	m_vecAdj.resize(m_vecTile.size());

	for( int i =0; i< CY; ++i)
	{
		for(int j = 0; j <CX; ++j)
		{
			int iIndex = i * CX + j;

			// 맨 윗줄x && 맨 왼쪽 줄x
			if ((0 != i) && (0 != iIndex % (CX * 2)))
			{
				// 홀->짝 20감소, 짝-> 홀 21 감소

				if ((0 != i % 2) && (!m_vecTile[iIndex - CX]->byOption))
					m_vecAdj[iIndex].push_back(m_vecTile[iIndex - CX]);

				else if ((0 == i % 2) && (!m_vecTile[iIndex - (CX + 1)]->byOption))
					m_vecAdj[iIndex].push_back(m_vecTile[iIndex - (CX + 1)]);
			}

			// 맨 윗줄x && 맨 오른쪽 줄x
			if ((0 != i) && ((CX * 2 - 1) != iIndex % (CX * 2)))
			{
				// 홀->짝 19감소, 짝-> 홀 20 감소

				if ((0 != i % 2) && (!m_vecTile[iIndex - (CX - 1)]->byOption))
					m_vecAdj[iIndex].push_back(m_vecTile[iIndex - (CX - 1)]);

				else if ((0 == i % 2) && (!m_vecTile[iIndex - CX]->byOption))
					m_vecAdj[iIndex].push_back(m_vecTile[iIndex - CX]);
			}

			// 맨 아래쪽 줄x && 맨 왼쪽 줄x
			if ((CY - 1 != i) && (0 != iIndex % (CX * 2)))
			{
				// 홀->짝 20증가, 짝-> 홀 19 증가

				if ((0 != i % 2) && (!m_vecTile[iIndex + CX]->byOption))
					m_vecAdj[iIndex].push_back(m_vecTile[iIndex + CX]);

				else if ((0 == i % 2) && (!m_vecTile[iIndex + (CX - 1)]->byOption))
					m_vecAdj[iIndex].push_back(m_vecTile[iIndex + (CX - 1)]);
			}


			// 맨 아래줄x && 맨 오른쪽 줄x
			if ((CY - 1 != i) && ((CX * 2 - 1) != iIndex % (CX * 2)))
			{
				// 홀->짝 21 증가, 짝-> 홀 20 증가

				if ((0 != i % 2) && (!m_vecTile[iIndex + (CX + 1)]->byOption))
					m_vecAdj[iIndex].push_back(m_vecTile[iIndex + (CX + 1)]);

				else if ((0 == i % 2) && (!m_vecTile[iIndex + CX]->byOption))
					m_vecAdj[iIndex].push_back(m_vecTile[iIndex + CX]);
			}


		}
	}


	return S_OK;
}
