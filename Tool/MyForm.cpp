// MyForm.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool.h"
#include "MyForm.h"
#include "MainFrm.h"
#include "ToolView.h"
#include "CToolObj.h"


// CMyForm

IMPLEMENT_DYNCREATE(CMyForm, CFormView)

CMyForm::CMyForm()
	: CFormView(IDD_MYFORM)
{

}

CMyForm::~CMyForm()
{
}

void CMyForm::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK1, m_Check);
}

BEGIN_MESSAGE_MAP(CMyForm, CFormView)
	ON_BN_CLICKED(IDC_BUTTON1, &CMyForm::OnUnitTool)
	ON_BN_CLICKED(IDC_BUTTON4, &CMyForm::OnObjTool)
	ON_BN_CLICKED(IDC_BUTTON8, &CMyForm::OnPathFind)
	ON_BN_CLICKED(IDC_BUTTON9, &CMyForm::OnMapTool)

	ON_BN_CLICKED(IDC_BUTTON10, &CMyForm::OnSaveButton)
	ON_BN_CLICKED(IDC_BUTTON11, &CMyForm::OnTileToolClick)
	ON_BN_CLICKED(IDC_CHECK1, &CMyForm::onCheckBoxClick)
	ON_BN_CLICKED(IDC_BUTTON12, &CMyForm::OnLoadButton)
	ON_BN_CLICKED(IDC_BUTTON13, &CMyForm::OnAnimationButtonClick)
END_MESSAGE_MAP()


// CMyForm 진단입니다.

#ifdef _DEBUG
void CMyForm::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CMyForm::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG

void CMyForm::OnUnitTool()
{
	// GetSafeHwnd : 현재 다이얼로그 윈도우 핸들을 반환

	if(nullptr == m_UnitTool.GetSafeHwnd())
		m_UnitTool.Create(IDD_UNITTOOL);

	m_UnitTool.ShowWindow(SW_SHOW);
}


void CMyForm::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	//여기서 버튼 글씨 크기 조절 
	//m_Font.CreatePointFont(100, L"궁서");
	//GetDlgItem(IDC_BUTTON1)->SetFont(&m_Font);
	//GetDlgItem(IDC_BUTTON4)->SetFont(&m_Font);


}


void CMyForm::OnObjTool()
{
	if (nullptr == m_ObjTool.GetSafeHwnd())
		m_ObjTool.Create(IDD_OBJTOOL);

	m_ObjTool.ShowWindow(SW_SHOW);
}


void CMyForm::OnPathFind()
{
	if (nullptr == m_PathFind.GetSafeHwnd())
		m_PathFind.Create(IDD_CPathFind);

	m_PathFind.ShowWindow(SW_SHOW);


	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}




void CMyForm::OnMapTool()
{

	if (nullptr == m_MapTool.GetSafeHwnd())
		m_MapTool.Create(IDD_CMapTool);

	m_MapTool.ShowWindow(SW_SHOW);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}




void CMyForm::OnTileToolClick()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (nullptr == m_TileTool.GetSafeHwnd())
		m_TileTool.Create(IDD_CTileTool);
	
	m_TileTool.ShowWindow(SW_SHOW);

}


void CMyForm::OnAnimationButtonClick()
{
	//// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (nullptr == m_AnimationTool.GetSafeHwnd())
		m_AnimationTool.Create(IDD_CAnimationTool);
	
	m_AnimationTool.ShowWindow(SW_SHOW);

}



void CMyForm::OnSaveButton()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CMainFrame* pMainFrm  = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));
	
	
	// 배경 내용 저장 
	TCHAR		Background[MAX_PATH] = L"";

	if (!pToolView->m_pTerrain->m_wStrBackgroundKey.IsEmpty())
	{
		BGOBJECT* pBgObj = new BGOBJECT;

		pBgObj->wstrObjKey = pToolView->m_pTerrain->m_wStrBackgroundKey;

		pToolView->m_pToolObj->m_vBgObjectlist.push_back(pBgObj);
		lstrcpy(Background, pToolView->m_pTerrain->m_wStrBackgroundKey);

	}

	// CFileDialog : 파일 열기 또는 저장 작업에 필요한 대화 상자를 생성하는 MFC 객체

	CFileDialog	Dlg(FALSE,	// TRUE(불러오기), FALSE(다른 이름으로 저장)
		L"dat", // default 확장자명
		L"*.dat", // 대화 상자에 표시될 최초 파일명
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, // OFN_HIDEREADONLY(일기 전용 체크박스 숨김 옵션), OFN_OVERWRITEPROMPT(중복 파일 저장 시, 경고 메시지 띄움 옵션)
		L"Data Files(*.dat)|*.dat||", // 콤보 박스에 출력될 문자열
		this);	// 부모 윈도우 주소


	TCHAR szPath[MAX_PATH] = L"";
	GetCurrentDirectory(MAX_PATH, szPath);

	// PathRemoveFileSpec : 전체 경로 중 파일 이름만 잘라내는 함수, 만약 경로 상 파일 이름이 없다면 맨 마지막 폴더명을 잘라냄
	PathRemoveFileSpec(szPath);

	lstrcat(szPath, L"\\Data");

	// 대화 상자를 열었을 때 보이는 기본 경로
	Dlg.m_ofn.lpstrInitialDir = szPath;


	if (IDOK == Dlg.DoModal())
	{
		CString	str = Dlg.GetPathName().GetString();

		const TCHAR* pGetPath = str.GetString();



		HANDLE hFile = CreateFile(Dlg.GetPathName().GetString(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

		if (INVALID_HANDLE_VALUE == hFile)
		{
			AfxMessageBox(L"Fail to CreateFile");
			return;
		}

		DWORD	dwByte(0);
		DWORD	dwByte2(0);
		
		size_t TileVectorCount = pToolView->m_pTerrain->Get_VecTile().size();
		size_t ObjVectorCount = pToolView->m_pToolObj->m_vObjectlist.size();
		size_t BgObjVectorCount = pToolView->m_pToolObj->m_vBgObjectlist.size();

		TileVectorCount = int(TileVectorCount);
		ObjVectorCount = int(ObjVectorCount);
		BgObjVectorCount = int(BgObjVectorCount);


		// 타일 개수 및 오브젝트 개수 저장해주기 (읽어 올 때 필요함!) 
		WriteFile(hFile, &BgObjVectorCount, sizeof(int), &dwByte, nullptr);
		WriteFile(hFile, &TileVectorCount, sizeof(int), &dwByte, nullptr);
		WriteFile(hFile, &ObjVectorCount, sizeof(int), &dwByte, nullptr);
		

		for(auto& iter : pToolView->m_pToolObj->m_vBgObjectlist)
		{
			WriteFile(hFile, Background, sizeof(TCHAR)*MAX_PATH, &dwByte, nullptr);
		}

		//여기서 타일 정보 저장하기
		for (auto& pTile: pToolView->m_pTerrain->Get_VecTile())
		{
			WriteFile(hFile, pTile, sizeof(TILE), &dwByte, nullptr);
			
		}
		//여기는 오브젝트들 저장하는  코드 
		for (auto& pObj : pToolView->m_pToolObj->m_vObjectlist)
		{
			WriteFile(hFile, pObj, sizeof(OBJECT), &dwByte2, nullptr);
		}

		CloseHandle(hFile);
	}
	
	
	return; 
}

void CMyForm::OnLoadButton()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));
	CMiniView* pMiniView = dynamic_cast<CMiniView*>(pMainFrm->m_SecondSplitter.GetPane(0, 0));
	CMyForm* pMyForm = dynamic_cast<CMyForm*>(pMainFrm->m_SecondSplitter.GetPane(1, 0));

	CFileDialog	Dlg(TRUE,	// TRUE(불러오기), FALSE(다른 이름으로 저장)
		L"dat", // default 확장자명
		L"*.dat", // 대화 상자에 표시될 최초 파일명
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, // OFN_HIDEREADONLY(일기 전용 체크박스 숨김 옵션), OFN_OVERWRITEPROMPT(중복 파일 저장 시, 경고 메시지 띄움 옵션)
		L"Data Files(*.dat)|*.dat||", // 콤보 박스에 출력될 문자열
		this);	// 부모 윈도우 주소


	//파일 경로 가져오기
	TCHAR szPath[MAX_PATH] = L"";

	//TCHAR szPath[MAX_PATH] = L"";
	GetCurrentDirectory(MAX_PATH, szPath);

	// PathRemoveFileSpec : 전체 경로 중 파일 이름만 잘라내는 함수, 만약 경로 상 파일 이름이 없다면 맨 마지막 폴더명을 잘라냄
	PathRemoveFileSpec(szPath);

	lstrcat(szPath, L"\\Data");

	Dlg.m_ofn.lpstrInitialDir = szPath;
	
	if (IDOK == Dlg.DoModal())
	{

		CString	str = Dlg.GetPathName().GetString();

		const TCHAR* pGetPath = str.GetString();

		//핸들 열기
		HANDLE hFile = CreateFile(pGetPath, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

		//핸들이 안열렸을시 
		if (INVALID_HANDLE_VALUE == hFile)
			return;

		DWORD	dwByte(0);
		DWORD   dwWritten(0);


		TILE* pTile = nullptr;
		OBJECT* pObj = nullptr;
		BGOBJECT* pBgObj = nullptr;

		int TileCount(0);
		int ObjCount(0);
		int BgObjCount(0);


		// 이거 파일 읽는 순서 중요함 
		ReadFile(hFile, &BgObjCount, sizeof(int), &dwByte, nullptr);
		ReadFile(hFile, &TileCount, sizeof(int), &dwByte, nullptr);
		ReadFile(hFile, &ObjCount, sizeof(int), &dwByte, nullptr);

		//int a = 4; 

		//이거 각 벡터들 들고 오고 로드했을 때 각 벡터들의 값 다 초기화 시켜야함

		pToolView->m_pTerrain->Get_VecTile().clear();
		pToolView->m_pToolObj->m_vObjectlist.clear();
		pToolView->m_pToolObj->m_vBgObjectlist.clear();


		for (int i = 0; i < BgObjCount; i++)
		{
			TCHAR		Background[MAX_PATH] = L"";
			pBgObj = new BGOBJECT;
			ReadFile(hFile, Background, sizeof(TCHAR) * MAX_PATH, &dwByte, nullptr);
			//ReadFile(hFile, pBgObj, sizeof(BGOBJECT), &dwByte, nullptr);

			pBgObj->wstrObjKey = Background;

			pToolView->m_pToolObj->m_vBgObjectlist.push_back(pBgObj);
			pToolView->m_pTerrain->m_wStrBackgroundKey = Background;

		}


		for (int i = 0; i < TileCount; i++)
		{
			pTile = new TILE;
			ReadFile(hFile, pTile, sizeof(TILE), &dwByte, nullptr);
			pToolView->m_pTerrain->Get_VecTile().push_back(pTile);
		}

		for (int i = 0; i < ObjCount; i++)
		{
			pObj = new OBJECT;
			ReadFile(hFile, pObj, sizeof(OBJECT), &dwByte, nullptr);
			pToolView->m_pToolObj->m_vObjectlist.push_back(pObj);
		}

		CloseHandle(hFile);
	}

	
	CMapTool* pMapTool = &pMyForm->m_MapTool;
	//m_MapTool
	// 여기서 타일 개수 m_iTileX, m_iTileY 수정해주기 
	
	auto iter = pMapTool->m_MapPngImg.find(pToolView->m_pTerrain->m_wStrBackgroundKey);
	
	if (iter == pMapTool->m_MapPngImg.end())
		return;

	pMapTool->m_iTileX = iter->second->GetWidth() / TILECX;
	pMapTool->m_iTileY = iter->second->GetHeight() / (TILECY / 2);


	pToolView->Update();
	pToolView->Invalidate(FALSE);
	pMiniView->Invalidate(FALSE);

	return;


}


void CMyForm::onCheckBoxClick()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int a = 4; 

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));
	CMiniView* pMiniView = dynamic_cast<CMiniView*>(pMainFrm->m_SecondSplitter.GetPane(0, 0));


	switch (m_Check.GetCheck())
	{
	case 0:
		pToolView->m_bTerrianRender = false;
		break;

	case 1:
		pToolView->m_bTerrianRender = true;
		break;
	default:
		break;
	}

	pMiniView->Invalidate(FALSE);
	pToolView->Invalidate(FALSE);

}






