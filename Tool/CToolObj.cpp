#include "stdafx.h"
#include "CToolObj.h"
#include "Device.h"
#include "MainFrm.h"
#include "ToolView.h"
#include "ObjTool.h"
#include "MyForm.h"

CToolObj::CToolObj()
{

}

CToolObj::~CToolObj()
{
	Release();
}

void CToolObj::Init()
{
}

void CToolObj::Update()
{
	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));

	//D3DXMATRIX		matWorld, matScale, matRot, matTrans;

	D3DXMATRIX	matWorld, matScale, matRot, matTrans;
	//나중에 회전기능도 생각해보기

	D3DXVECTOR3 pt = Get_Mouse(); // 이거 말고 해당창의 마우스값가져오는방법

	
	//POINT pt;
	//GetCursorPos(&pt); // 화면 좌표에서 마우스 위치를 가져옴
	//ScreenToClient(pToolView->GetSafeHwnd(), &pt); // 화면 좌표를 클라이언트 좌표로 변환

	D3DXMatrixIdentity(&matWorld);
	D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
	D3DXMatrixTranslation(&matTrans,
		pt.x,
		pt.y, 0.f);

	matWorld = matScale * matTrans;

	RECT	rc{};

	GetClientRect(pToolView->GetSafeHwnd(), &rc);

	float	fRatioX = WINCX / float(rc.right - rc.left);
	float	fRatioY = WINCY / float(rc.bottom - rc.top);

	Set_Ratio(&matWorld, fRatioX, fRatioY);

	CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

	//m_WorldMatirx = matWorld;


}

void CToolObj::Render()
{
	
	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));


	CMyForm* pMyForm = dynamic_cast<CMyForm*>(pMainFrm->m_SecondSplitter.GetPane(1, 0));	
	CObjTool* pObjTool = &pMyForm->m_ObjTool;

	//m_ObjTool 에서 가져오기 오브젝트 리스트들


	if (!pObjTool->m_wstrObjKey.IsEmpty())
	{
		//CDevice::Get_Instance()->Render_Begin();

		const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture(pObjTool->m_wstrObjKey, pObjTool->m_wstrStateKey, pObjTool->m_iCnt);


		float	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
		float	fCenterY = pTexInfo->tImgInfo.Height / 2.f;


		CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
			nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f),
			nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
			D3DCOLOR_ARGB(128, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지
	}


	if (!m_vObjectlist.empty())
	{
		for (auto& iter : m_vObjectlist)
		{
			D3DXMATRIX	matWorld, matScale, matRot, matTrans;

			D3DXMatrixIdentity(&matWorld);
			D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
			D3DXMatrixTranslation(&matTrans,
				iter->vPos.x - pToolView->GetScrollPos(0),
				iter->vPos.y - pToolView->GetScrollPos(1), 0.f);

			matWorld = matScale * matTrans;

			RECT	rc{};

			GetClientRect(pToolView->GetSafeHwnd(), &rc);

			float	fRatioX = WINCX / float(rc.right - rc.left);
			float	fRatioY = WINCY / float(rc.bottom - rc.top);

			Set_Ratio(&matWorld, fRatioX, fRatioY);

			CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

			const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture((iter->wstrObjKey).c_str(), (iter->wstrStateKey).c_str(), iter->iCnt);


			float	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
			float	fCenterY = pTexInfo->tImgInfo.Height / 2.f;


			CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
				nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
				&D3DXVECTOR3(fCenterX, fCenterY, 0.f),
				nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
				D3DCOLOR_ARGB(255, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지

		}
	}
	
}

void CToolObj::MiniRender()
{
	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));


	CMyForm* pMyForm = dynamic_cast<CMyForm*>(pMainFrm->m_SecondSplitter.GetPane(1, 0));
	CObjTool* pObjTool = &pMyForm->m_ObjTool;

	if (!m_vObjectlist.empty())
	{
		for (auto& iter : m_vObjectlist)
		{
			D3DXMATRIX	matWorld, matScale, matRot, matTrans;

			D3DXMatrixIdentity(&matWorld);
			D3DXMatrixScaling(&matScale, 1.f, 1.f, 1.f);
			D3DXMatrixTranslation(&matTrans,
				iter->vPos.x,
				iter->vPos.y, 0.f);

			matWorld = matScale * matTrans;

			RECT	rc{};

			GetClientRect(pToolView->GetSafeHwnd(), &rc);


			float	CX = (rc.right - rc.left);
			float	CY = (rc.bottom - rc.top);
			
			const TEXINFO* pTexInfo2 = CTextureMgr::Get_Instance()->Get_Texture(pToolView->m_pTerrain->m_wStrBackgroundKey);
			int i_ImgCX = pTexInfo2->tImgInfo.Width;
			int i_ImgCY = pTexInfo2->tImgInfo.Height;

			//float	fRatioX = WINCX / float(rc.right - rc.left);
			//float	fRatioY = WINCY / float(rc.bottom - rc.top);
			// 이제 비율 계산 
			float i_RatioCX = (float)CX / (float)i_ImgCX;
			float i_RatioCY = (float)CY / (float)i_ImgCY;

			Set_Ratio(&matWorld, i_RatioCX, i_RatioCY);

			CDevice::Get_Instance()->Get_Sprite()->SetTransform(&matWorld);

			const TEXINFO* pTexInfo = CTextureMgr::Get_Instance()->Get_Texture((iter->wstrObjKey).c_str(), (iter->wstrStateKey).c_str(), iter->iCnt);


			float	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
			float	fCenterY = pTexInfo->tImgInfo.Height / 2.f;


			CDevice::Get_Instance()->Get_Sprite()->Draw(pTexInfo->pTexture,
				nullptr, // 출력할 이미지 영역의 RECT 주소, NULL인 경우 0, 0 기준으로 출력
				&D3DXVECTOR3(fCenterX, fCenterY, 0.f),
				nullptr, // 텍스처를 출력할 위치 좌표, VEC3주소, 스크린상 0, 0 좌표에 출력
				D3DCOLOR_ARGB(255, 255, 255, 255)); // 출력할 원본 이미지와 섞을 색상, 0xffffffff를 넘겨주면 원본색 유지

		}
	}
}

void CToolObj::Release()
{
	for_each(m_vObjectlist.begin(), m_vObjectlist.end(), Safe_Delete<OBJECT*>);
	m_vObjectlist.clear();

}

void CToolObj::LButtonClick()
{
	
}

void CToolObj::Set_Ratio(D3DXMATRIX* pOut, float fX, float fY)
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
