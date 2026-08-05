// MapTool.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool.h"
#include "ObjTool.h"
#include "afxdialogex.h"
#include "FileInfo.h"
#include "MainFrm.h"
#include "MyForm.h"
#include "ToolView.h"
#include "CToolObj.h"

int  ExtractNumber(const CString& str);
bool CompareFileNames(const CString& a, const CString& b);
bool cmp(int a, int b) { return a > b; }
// CMapTool 대화 상자입니다.

IMPLEMENT_DYNAMIC(CObjTool, CDialog)

CObjTool::CObjTool(CWnd* pParent /*=NULL*/)
	: CDialog(IDD_OBJTOOL, pParent)
	, m_iDrawId(0) 
	, m_strFindName(L"")
	, m_iIndex(0)
	, m_fObjPosX(0)
	, m_fObjPosY(0)
{
	
}

CObjTool::~CObjTool()
{
}


BOOL CObjTool::OnInitDialog()
{


	CDialog::OnInitDialog();
	TCHAR szFileName[MAX_STR] = L"";

	//검색할 경로 및 파일
    //특정 확장자를 갖는 파일을 검색하고 싶으면 '경로/*.jpg' 등으로 사용
	//CString tpath = _T("폴더 경로/*.*");
	CString tpath = _T("../Texture/Object/*.*");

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

		// folder 일 경우는 continue
		if (finder.IsDirectory() /*|| finder.IsDots()*/ )
		{
			CString FileName = finder.GetFileName();
			FileName = finder.GetFileTitle();

			if (FileName != _T("") && FileName != _T("."))
			{
				m_ListBox.AddString(FileName);

				// 하위 폴더 재귀 호출
				CString newPath = finder.GetFilePath() + _T("/*.*");
				RecursiveFileFind(newPath, &m_ListBox2);
			}
		}

	}

	finder.Close();

	return TRUE;  
}



void CObjTool::RecursiveFileFind(const CString& path, CListBox* pListBox)
{
	CFileFind finder;
	BOOL bWorking = finder.FindFile(path);

	//vector<CString> m_vForSequence;



	while (bWorking)
	{
		bWorking = finder.FindNextFile();

		CString fileName = finder.GetFileName();
		BOOL isDir = finder.IsDirectory();

		if (isDir)
		{
			// "."과 ".."은 무시
			if (fileName != _T(".") && fileName != _T(".."))
			{
				// 폴더 추가
				pListBox->AddString(_T("Directory: ") + fileName);

				// 하위 폴더 재귀 호출
				CString newPath = finder.GetFilePath() + _T("/*.*");
				RecursiveFileFind(newPath, pListBox);
			}
		}
		else
		{
			CString filePath = L"";
			// 파일 추가
			CImage* pPngImage = new CImage;

			filePath = finder.GetFilePath();
			pPngImage->Load(filePath);

			fileName = finder.GetFileTitle();

			m_ObjPngImg.insert({ fileName, pPngImage });

			m_vObjlist.push_back(fileName);

			//pListBox->AddString(fileName);
		}


		
	}

	sort(m_vObjlist.begin(), m_vObjlist.end(), CompareFileNames);
}





void CObjTool::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_ListBox);
	DDX_Control(pDX, IDC_PICTURE, m_Picture);
	DDX_Control(pDX, IDC_LIST2, m_ListBox2);
	DDX_Control(pDX, IDC_LIST3, m_ListBox3);
	DDX_Text(pDX, IDC_EDIT1, m_fObjPosX);
	DDX_Text(pDX, IDC_EDIT2, m_fObjPosY);
}


BEGIN_MESSAGE_MAP(CObjTool, CDialog)
	ON_LBN_SELCHANGE(IDC_LIST1, &CObjTool::OnListBox)
	ON_WM_DROPFILES()
	ON_WM_DESTROY()
	//ON_BN_CLICKED(IDC_BUTTON1, &CObjTool::OnSaveData)


	ON_LBN_SELCHANGE(IDC_LIST2, &CObjTool::OnListBox2)
	ON_LBN_DBLCLK(IDC_LIST2, &CObjTool::OnLbnDblclkList2)
	ON_BN_CLICKED(IDOK, &CObjTool::OnBnClickedOk)
	ON_LBN_SELCHANGE(IDC_LIST3, &CObjTool::OnLbnSelchangeList3)
	ON_BN_CLICKED(IDC_BUTTON9, &CObjTool::OnBnDeleteButton)
	ON_BN_CLICKED(IDC_BUTTON10, &CObjTool::OnUpdateData)
END_MESSAGE_MAP()


// CMapTool 메시지 처리기입니다.


void CObjTool::Horizontal_Scroll()
{
	CString		strName;

	CSize		Size;

	int			iWidth(0);

	CDC*	pDC = m_ListBox.GetDC();

	// GetCount : 리스트 박스 목록의 개수를 반환
	for (int i = 0; i < m_ListBox.GetCount(); ++i)
	{
		m_ListBox.GetText(i, strName);

		// 현재 문자열의 길이를 픽셀 단위로 변환
		Size = pDC->GetTextExtent(strName);

		if (Size.cx > iWidth)
			iWidth = Size.cx;
	}

	m_ListBox.ReleaseDC(pDC);

	// GetHorizontalExtent : 리스트 박스가 가로로 스크롤 할 수 있는 최대 범위를 얻어옴
	if (iWidth > m_ListBox.GetHorizontalExtent())
		m_ListBox.SetHorizontalExtent(iWidth);

}

void CObjTool::OnListBox()
{
	UpdateData(TRUE);

	m_ListBox2.ResetContent();

	CString		strFindName;

	int	iIndex = m_ListBox.GetCurSel();

	if (LB_ERR == iIndex)
		return;

	m_ListBox.GetText(iIndex, strFindName);


	int i(0);

	for (; i < strFindName.GetLength(); ++i)
	{
		// isdigit : 매개 변수로 전달받은 글자가 단일 문자인지 아니면 숫자 형태의 문자인지 구별하는 함수
		// 숫자 형태의 문자로 판명될 경우 0이 아닌 값을 리턴

		if (0 != isdigit(strFindName[i]))
			break;
	}
	// Delete(index, count) : 인덱스 위치로부터 카운트만큼 문자를 모두 삭제하는 함수
	strFindName.Delete(i, strFindName.GetLength());

	// _tstoi : 유니코드 문자열을 정수형으로 변환하는 함수
	// 
	//============================================================
	//m_iDrawId = _tstoi(strFindName); // 여기서 작업해야할듯 
	//============================================================

	CString test; 

	for(auto& iter : m_vObjlist)
	{
		test = iter; 

		for (; i < strFindName.GetLength(); ++i)
		{
			// isdigit : 매개 변수로 전달받은 글자가 단일 문자인지 아니면 숫자 형태의 문자인지 구별하는 함수
			// 숫자 형태의 문자로 판명될 경우 0이 아닌 값을 리턴

			if (0 != isdigit(test[i]))
				break;
		}
		// Delete(index, count) : 인덱스 위치로부터 카운트만큼 문자를 모두 삭제하는 함수
		test.Delete(i, test.GetLength());



		if (test == strFindName)
		{
			//int a = 4; // 야매로 해버림;; ㅈㅅㅈㅅ 
			m_ListBox2.AddString(iter);
		}
	}



	UpdateData(FALSE);
}


void CObjTool::OnDropFiles(HDROP hDropInfo)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	UpdateData(TRUE);

	CDialog::OnDropFiles(hDropInfo);
	
	TCHAR	szFilePath[MAX_PATH] = L"";
	TCHAR	szFileName[MAX_STR] = L"";

	// DragQueryFile : 드롭된 파일의 정보를 얻어오는 함수
	// 두 번째 인자값이 0xffffffff(-1)인 경우 드롭된 파일의 개수를 반환

	int		iFileCnt = DragQueryFile(hDropInfo, 0xffffffff, nullptr, 0);

	for (int i = 0; i < iFileCnt; ++i)
	{
		DragQueryFile(hDropInfo, i, szFilePath, MAX_PATH);

		CString strRelative = CFileInfo::ConvertRelativePath(szFilePath);

		CString	strFileName = PathFindFileName(strRelative);

		lstrcpy(szFileName, strFileName.GetString());
		
		// PathRemoveExtension : 확장자명을 없애는 함수
		PathRemoveExtension(szFileName);

		strFileName = szFileName;

		auto iter = m_ObjPngImg.find(strFileName);

		if (iter == m_ObjPngImg.end())
		{
			CImage*		pPngImage = new CImage;
			pPngImage->Load(strRelative);

			m_ObjPngImg.insert({ strFileName, pPngImage });
			m_ListBox.AddString(szFileName);
		}	
	}

	Horizontal_Scroll();

	UpdateData(FALSE);
}


void CObjTool::OnDestroy()
{
	CDialog::OnDestroy();

	for_each(m_ObjPngImg.begin(), m_ObjPngImg.end(), [](auto& MyPair)
	{
		MyPair.second->Destroy();
		Safe_Delete(MyPair.second);
	});

	m_ObjPngImg.clear();

}


//void CObjTool::OnSaveData()
//{
//	CFileDialog		Dlg(FALSE,	// TRUE(불러오기), FALSE(다른 이름으로 저장)
//		L"dat", // default 확장자명
//		L"*.dat", // 대화 상자에 표시될 최초 파일명
//		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, // OFN_HIDEREADONLY(일기 전용 체크박스 숨김 옵션), OFN_OVERWRITEPROMPT(중복 파일 저장 시, 경고 메시지 띄움 옵션)
//		L"Data Files(*.dat)|*.dat||", // 콤보 박스에 출력될 문자열
//		this);	// 부모 윈도우 주소
//
//
//	TCHAR		szPath[MAX_PATH] = L"";
//
//	GetCurrentDirectory(MAX_PATH, szPath);
//
//	PathRemoveFileSpec(szPath);
//
//	lstrcat(szPath, L"\\Data");
//
//	// 대화 상자를 열었을 때 보이는 기본 경로
//	Dlg.m_ofn.lpstrInitialDir = szPath;
//
//	// DoModal : 대화 상자의 생성 여부를 판단
//	if (IDOK == Dlg.DoModal())
//	{
//		// GetPathName : 선택된 경로를 반환, GetString : cstring 클래스 문자열을 원시 데이터 타입으로 변환하여 반환
//		CString	str = Dlg.GetPathName().GetString();
//
//		const TCHAR*	pGetPath = str.GetString();
//
//		HANDLE hFile = CreateFile(pGetPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
//
//		if (INVALID_HANDLE_VALUE == hFile)
//			return;
//		
//		CMainFrame*	pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
//		CToolView*	pMainView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 1));
//
//		CTerrain*	pTerrain = pMainView->m_pTerrain;
//
//		vector<TILE*>&	vecTile = pTerrain->Get_VecTile();
//
//		if (vecTile.empty())
//			return;
//
//		DWORD	dwByte(0);
//
//		for (auto& pTile : vecTile)
//			WriteFile(hFile, pTile, sizeof(TILE), &dwByte, nullptr);
//	
//		CloseHandle(hFile);
//	}
//}




// sort를 위한 함수 2가지 
// ==========================================================================
int ExtractNumber(const CString& str)
{
	int number = 0;
	bool foundDigit = false;

	for (int i = 0; i < str.GetLength(); ++i)
	{
		if (isdigit(str[i]))
		{
			number = number * 10 + (str[i] - '0');
			foundDigit = true;
		}
		else if (foundDigit)
		{
			// 더 이상 숫자가 아니면 종료
			break;
		}
	}

	return number;
}

bool CompareFileNames(const CString& a, const CString& b)
{
	int numA = ExtractNumber(a);
	int numB = ExtractNumber(b);

	if (numA == numB)
	{
		return a.CompareNoCase(b) < 0; // 숫자가 같으면 알파벳 순서로 비교
	}
	return numA < numB; // 숫자 순서로 비교
	
}


void CObjTool::OnListBox2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	UpdateData(TRUE);

	CString		strFindName;

	int	iIndex = m_ListBox2.GetCurSel();

	if (LB_ERR == iIndex)
		return;

	m_ListBox2.GetText(iIndex, strFindName);

	auto iter = m_ObjPngImg.find(strFindName);

	if (iter == m_ObjPngImg.end())
		return;

	m_Picture.SetBitmap(*(iter->second));

	m_strFindName = strFindName;

	UpdateData(FALSE);
}


void CObjTool::OnLbnDblclkList2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//이제 여기서  해당 이미지 출력 알파값 128으로 

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));

	
	//문자만 추출
	int i(0);

	CString wstrStateKey = L"";

	wstrStateKey = m_strFindName;

	for (i = 0; i < wstrStateKey.GetLength(); ++i)
	{
		// isdigit : 매개 변수로 전달받은 글자가 단일 문자인지 아니면 숫자 형태의 문자인지 구별하는 함수
		// 숫자 형태의 문자로 판명될 경우 0이 아닌 값을 리턴

		if (0 != isdigit(wstrStateKey[i]))
			break;
	}
	// Delete(index, count) : 인덱스 위치로부터 카운트만큼 문자를 모두 삭제하는 함수
	wstrStateKey.Delete(i, wstrStateKey.GetLength());

	// 숫자만 추출


	for (i = 0; i < m_strFindName.GetLength(); ++i)
	{
		// isdigit : 매개 변수로 전달받은 글자가 단일 문자인지 아니면 숫자 형태의 문자인지 구별하는 함수
		// 숫자 형태의 문자로 판명될 경우 0이 아닌 값을 리턴

		if (0 != isdigit(m_strFindName[i]))
			break;
	}
	// Delete(index, count) : 인덱스 위치로부터 카운트만큼 문자를 모두 삭제하는 함수
	m_strFindName.Delete(0, i);


	// 텍스처 가져올 키값들 
	m_wstrObjKey = L"Object";
	m_wstrStateKey = wstrStateKey;
	m_iCnt = _tstoi(m_strFindName);
}


void CObjTool::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialog::OnOK();

	// 여기서 해제시키자
	m_wstrObjKey = L"";
	m_wstrStateKey = L"";
}


void CObjTool::OnLbnSelchangeList3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	
	UpdateData(TRUE);

	CString		strFindName;

	int	iIndex = m_ListBox3.GetCurSel();

	m_iIndex = iIndex;


	CMainFrame* pMainFrm  = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));
	

	m_fObjPosX = pToolView->m_pToolObj->m_vObjectlist[iIndex]->vPos.x;
	m_fObjPosY = pToolView->m_pToolObj->m_vObjectlist[iIndex]->vPos.y;

	//pToolView->m_pToolObj->m_vObjectlist.erase(pToolView->m_pToolObj->m_vObjectlist.begin() + iIndex);


	UpdateData(FALSE);

}


void CObjTool::OnBnDeleteButton()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));

	pToolView->m_pToolObj->m_vObjectlist.erase(pToolView->m_pToolObj->m_vObjectlist.begin() + m_iIndex);

	m_ListBox3.DeleteString(m_iIndex);


	pToolView->Invalidate(FALSE);

	UpdateData(FALSE);

}


void CObjTool::OnUpdateData()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);

	CMainFrame* pMainFrm = dynamic_cast<CMainFrame*>(AfxGetApp()->GetMainWnd());
	CToolView* pToolView = dynamic_cast<CToolView*>(pMainFrm->m_MainSplitter.GetPane(0, 0));

	pToolView->m_pToolObj->m_vObjectlist[m_iIndex]->vPos.x = m_fObjPosX;
	pToolView->m_pToolObj->m_vObjectlist[m_iIndex]->vPos.y = m_fObjPosY;


	pToolView->Invalidate(FALSE);
	UpdateData(FALSE);
}
