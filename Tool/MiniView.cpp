// MiniView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool.h"
#include "MiniView.h"
#include "Device.h"
#include "MainFrm.h"
#include "ToolView.h"
#include "CToolObj.h"

// CMiniView

IMPLEMENT_DYNCREATE(CMiniView, CView)

CMiniView::CMiniView()
	:m_fMiniMapCX(0)
	,m_fMiniMapCY(0)
{

}

CMiniView::~CMiniView()
{
}

BEGIN_MESSAGE_MAP(CMiniView, CView)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CMiniView 그리기입니다.

void CMiniView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();

	// AfxGetMainWnd : 현재 구동하는 쓰레드로부터 wnd를 반환, 메인 쓰레드일 경우 정상적인 동작
	//CMainFrame*	pMainFrm = (CMainFrame*)AfxGetMainWnd();

	// AfxGetApp : 메인 쓰레드를 갖고 있는 현재 메인 APP을 반환
	CMainFrame*	pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	// GetParentFrame: 현재 view를 둘러싸고 있는 상위 FrameWnd를 반환
	// CMainFrame*	pMainFrm = dynamic_cast<CMainFrame*>(GetParentFrame());
	
	CToolView*		pMainView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));
	
	CTerrain*		pTerrain = pMainView->m_pTerrain;


	CDevice::Get_Instance()->Render_Begin();

	pTerrain->Mini_Render();

	//만약 오류 발생하면 여기서 이거 주석거삼 ㅋㅋ 가장 최근에 추가한 코드라 
	pMainView->m_pToolObj->MiniRender();

	CDevice::Get_Instance()->Render_End(m_hWnd);
}


// CMiniView 진단입니다.

#ifdef _DEBUG
void CMiniView::AssertValid() const
{
	CView::AssertValid();
}

#ifndef _WIN32_WCE
void CMiniView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif
#endif //_DEBUG




//크기가 달라질때 호출되는 함수
void CMiniView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	m_fMiniMapCX = cx;
	m_fMiniMapCY = cy; 

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}
