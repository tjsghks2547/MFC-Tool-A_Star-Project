// CTileTool.cpp: 구현 파일
//

#include "stdafx.h"
#include "Tool.h"
#include "afxdialogex.h"
#include "CTileTool.h"
#include "MainFrm.h"


// CTileTool 대화 상자

IMPLEMENT_DYNAMIC(CTileTool, CDialog)

CTileTool::CTileTool(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CTileTool, pParent)
{


}

CTileTool::~CTileTool()
{


}


BOOL CTileTool::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	TCHAR szFileName[MAX_STR] = L"";

	//검색할 경로 및 파일
	//특정 확장자를 갖는 파일을 검색하고 싶으면 '경로/*.jpg' 등으로 사용
	//CString tpath = _T("폴더 경로/*.*");
	CString tpath = _T("../Texture/Stage/Tile/*.*");


	//CString tpath = _T("../Texture/Object/*.*");


	// 검색 클래스
	CFileFind finder;

	// CFileFind는 파일, 디렉터리가 존재하면 TRUE 를 반환함
	BOOL bWorking = finder.FindFile(tpath); //



	CString fileName;
	CString DirName;
	CString filePath;

	vector<CString> fileNames;

	int fileCount = 0;

	while (bWorking)
	{
		//다음 파일 or 폴더 가 존재하면다면 TRUE 반환
		bWorking = finder.FindNextFile();


		CString FileName = finder.GetFileName();
		FileName = finder.GetFileTitle();

		// folder 일 경우는 continue
		if (finder.IsDirectory() /*|| finder.IsDots()*/)
			continue;


		else if(FileName != _T("") && FileName != _T("."))
		{
			CString filePath = L"";
			CImage* pPngImage = new CImage;
			
			filePath = finder.GetFilePath();
			pPngImage->Load(filePath);

			m_TilePngImg.insert({ FileName,pPngImage });
			m_TileListBox.AddString(FileName);
		};

	}

	finder.Close();

	//콤보 박스 내용 넣기 

	m_ComboBox.AddString(L"NONE");
	m_ComboBox.AddString(L"BLOCK");
	m_ComboBox.AddString(L"PORTAL");
	m_ComboBox.AddString(L"EVENT");
	m_ComboBox.AddString(L"SPECIAL");


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}



void CTileTool::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_TileListBox);
	DDX_Control(pDX, IDC_PICUTRE, m_Picture);
	DDX_Control(pDX, IDC_COMBO1, m_ComboBox);
}


BEGIN_MESSAGE_MAP(CTileTool, CDialog)
	ON_LBN_SELCHANGE(IDC_LIST1, &CTileTool::OnLbnSelchangeList1)
	ON_CBN_SELCHANGE(IDC_COMBO1, &CTileTool::OnCbnSelchangeCombo1)

	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDOK, &CTileTool::OnBnClickedOk)
END_MESSAGE_MAP()


// CTileTool 메시지 처리기




void CTileTool::OnLbnSelchangeList1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);


	CString		strFindName;

	int iIndex = m_TileListBox.GetCurSel();

	if (LB_ERR == iIndex)
		return;

	
	m_TileListBox.GetText(iIndex, strFindName);

	auto iter = m_TilePngImg.find(strFindName);

	if (iter == m_TilePngImg.end())
		return;

	// Picture Control 값 
	m_Picture.SetBitmap(*(iter->second));

	UpdateData(FALSE);

	
}



void CTileTool::OnCbnSelchangeCombo1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	
	CString		strFindName;

	int iIndex = m_ComboBox.GetCurSel();

	m_ComboBox.GetLBText(iIndex, strFindName);

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CMyForm* pMyForm = dynamic_cast<CMyForm*>(pMainFrm->m_SecondSplitter.GetPane(1, 0));

	CObjTool* pObjTool = &pMyForm->m_ObjTool;

	pObjTool->m_iDrawId = iIndex;

	//strFindName;

}







//창이 열렸을때 호출되는 함수 
void CTileTool::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialog::OnShowWindow(bShow, nStatus);

	m_bTilePicking = true;

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

// 창이 닫혔을 때 호출되는 함수 IDOK 버튼 건드리면 될거고 
// IDOK 버튼 클릭 함수 
void CTileTool::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialog::OnOK();

	m_bTilePicking = false;
}
