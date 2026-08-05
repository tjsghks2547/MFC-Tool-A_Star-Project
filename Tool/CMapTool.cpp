// CMapTool.cpp: 구현 파일
//

#include "stdafx.h"
#include "Tool.h"
#include "afxdialogex.h"
#include "CMapTool.h"
#include "MyForm.h"
#include "MainFrm.h"
#include "ToolView.h"
#include "Terrain.h"
#include "MiniView.h"



// CMapTool 대화 상자

IMPLEMENT_DYNAMIC(CMapTool, CDialog)

void ResizeImage(CImage& srcImage, int newWidth, int newHeight, CImage& dstImage)
{
	// 새로운 크기로 CImage 객체 생성
	dstImage.Create(newWidth, newHeight, srcImage.GetBPP());

	// 원본 이미지와 대상 이미지를 위한 DC 가져오기
	CDC* pSrcDC = CDC::FromHandle(srcImage.GetDC());
	CDC* pDestDC = CDC::FromHandle(dstImage.GetDC());

	// 이미지 리사이즈
	pDestDC->SetStretchBltMode(HALFTONE);
	pDestDC->StretchBlt(0, 0, newWidth, newHeight, pSrcDC, 0, 0, srcImage.GetWidth(), srcImage.GetHeight(), SRCCOPY);

	// DC 릴리스
	srcImage.ReleaseDC();
	dstImage.ReleaseDC();
}

CMapTool::CMapTool(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CMapTool, pParent)
	, m_iTileX(0)
	, m_iTileY(0)
{
	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	TCHAR szFileName[MAX_STR] = L"";

	//검색할 경로 및 파일
	//특정 확장자를 갖는 파일을 검색하고 싶으면 '경로/*.jpg' 등으로 사용
	//CString tpath = _T("폴더 경로/*.*");
	CString tpath = _T("../Map/*.png*");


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

		// folder 일 경우는 continue
		if (finder.IsDirectory() || finder.IsDots())
			continue;



		//파일의 이름
		CString _fileName = finder.GetFileName();
		fileName = finder.GetFileTitle(); // 파일 이름에서 확장자 제거 


		filePath = finder.GetFilePath(); // 해당 파일의 전체 파일 경로를 가져옴

		auto iter = m_MapPngImg.find(filePath);

		if (iter == m_MapPngImg.end())
		{
			CImage* pPngImage = new CImage;
			pPngImage->Load(filePath);
			//pPngImage->StretchBlt(pPngImage->GetDC(), 0, 0, 500, 500, SRCCOPY);

			m_MapPngImg.insert({ fileName, pPngImage });

		}

		//읽어온 파일 이름을 리스트박스에 넣음
		//m_ListBox.AddString(fileName);
	}

	finder.Close();


}

CMapTool::~CMapTool()
{
}


BOOL CMapTool::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	TCHAR szFileName[MAX_STR] = L"";

	//검색할 경로 및 파일
	//특정 확장자를 갖는 파일을 검색하고 싶으면 '경로/*.jpg' 등으로 사용
	//CString tpath = _T("폴더 경로/*.*");
	CString tpath = _T("../Map/*.png*");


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

		// folder 일 경우는 continue
		if (finder.IsDirectory() || finder.IsDots())
			continue;



		//파일의 이름
		CString _fileName = finder.GetFileName();
		fileName = finder.GetFileTitle(); // 파일 이름에서 확장자 제거 


		filePath = finder.GetFilePath(); // 해당 파일의 전체 파일 경로를 가져옴

		auto iter = m_MapPngImg.find(filePath);

		if (iter == m_MapPngImg.end())
		{
			CImage* pPngImage = new CImage;
			pPngImage->Load(filePath);
			//pPngImage->StretchBlt(pPngImage->GetDC(), 0, 0, 500, 500, SRCCOPY);

			m_MapPngImg.insert({ fileName, pPngImage });
			
		}

		//읽어온 파일 이름을 리스트박스에 넣음
		m_ListBox.AddString(fileName);
	}

	finder.Close();


	//// 미니맵 넣어준 작업들 
	//HBITMAP hBitmap = (HBITMAP)LoadImage(nullptr,
	//	L"../Map/House.bmp",
	//	IMAGE_BITMAP, 800, 600,
	//	LR_LOADFROMFILE | LR_CREATEDIBSECTION);
	//
	//m_MiniMap.SetBitmap(hBitmap);


	return TRUE;  // return TRUE unless you set the focus to a control
	//// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
	//return TRUE;
}


void CMapTool::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PICTURE, m_Picture);
	DDX_Control(pDX, IDC_LIST2, m_ListBox);

	DDX_Text(pDX, IDC_EDIT1, m_iTileX);
	DDX_Text(pDX, IDC_EDIT2, m_iTileY);
}


BEGIN_MESSAGE_MAP(CMapTool, CDialog)
	ON_LBN_SELCHANGE(IDC_LIST2, &CMapTool::OnListBox)
	ON_BN_CLICKED(IDC_BUTTON3, &CMapTool::OnMakeMapButton)
	ON_BN_CLICKED(IDC_BUTTON5, &CMapTool::OnOkButton)
END_MESSAGE_MAP()


// CMapTool 메시지 처리기




void CMapTool::OnListBox()
{
	UpdateData(TRUE);

	CString		strFindName;

	int	iIndex = m_ListBox.GetCurSel();

	if (LB_ERR == iIndex)
		return;

	m_ListBox.GetText(iIndex, strFindName);

	auto iter = m_MapPngImg.find(strFindName);

	if (iter == m_MapPngImg.end())
		return;

	m_iTileX = iter->second->GetWidth() / TILECX;
	m_iTileY = iter->second->GetHeight() / (TILECY/2);

	//m_Picture.SetBitmap(*(iter->second));
	// 
	 // 원본 이미지를 CImage 객체로 가져오기
	CImage srcImage;
	srcImage.Attach(*(iter->second));

	// 리사이즈된 이미지를 위한 CImage 객체 생성
	CImage resizedImage;
	int newWidth = 900;  // 원하는 너비
	int newHeight = 500; // 원하는 높이

	// 이미지 리사이즈
	ResizeImage(srcImage, newWidth, newHeight, resizedImage);

	// 리사이즈된 이미지를 HBITMAP으로 변환
	HBITMAP hBitmap = (HBITMAP)resizedImage.Detach();

	// 리사이즈된 비트맵을 CStatic 컨트롤에 설정
	m_Picture.SetBitmap(hBitmap);

	// 원본 이미지 해제
	srcImage.Detach();

	int i(0);

	for (; i < strFindName.GetLength(); ++i)
	{
		// isdigit : 매개 변수로 전달받은 글자가 단일 문자인지 아니면 숫자 형태의 문자인지 구별하는 함수
		// 숫자 형태의 문자로 판명될 경우 0이 아닌 값을 리턴

		if (0 != isdigit(strFindName[i]))
			break;
	}
	// Delete(index, count) : 인덱스 위치로부터 카운트만큼 문자를 모두 삭제하는 함수
	//strFindName.Delete(0, i);

	// _tstoi : 유니코드 문자열을 정수형으로 변환하는 함수

	m_StrFindName = strFindName;

	UpdateData(FALSE);
}



//

void CMapTool::OnMakeMapButton()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	
	auto iter = m_MapPngImg.find(m_StrFindName);

	if (iter == m_MapPngImg.end())
		return;

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));
	
	CMiniView* pMiniView = dynamic_cast<CMiniView*>(pMainFrm->m_SecondSplitter.GetPane(0, 0));


	CTerrain* pTerrain = pToolView->m_pTerrain;

	pTerrain->m_wStrBackgroundKey = m_StrFindName;


	pTerrain->Update(); 
	pToolView->Update();

	//여기다가 miniview도 invalidate도 넣기 
	pToolView->Invalidate(FALSE);
	pMiniView->Invalidate(FALSE);
	

}


void CMapTool::OnOkButton()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

}
