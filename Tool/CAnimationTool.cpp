// CAnimationTool.cpp: 구현 파일
//

#include "stdafx.h"
#include "Tool.h"
#include "afxdialogex.h"
#include "CAnimationTool.h"





// CAnimationTool 대화 상자

IMPLEMENT_DYNAMIC(CAnimationTool, CDialog)


//이미지 리사이즈 함수
void ResizeImage2(CImage& srcImage, int newWidth, int newHeight, CImage& dstImage)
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



CAnimationTool::CAnimationTool(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CAnimationTool, pParent)
	, m_iFrameRate(0)
{

}

CAnimationTool::~CAnimationTool()
{
}

void CAnimationTool::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_ListBoxObj);
	DDX_Control(pDX, IDC_LIST2, m_ListBoxState);
	DDX_Control(pDX, IDC_LIST4, m_ListBoxDir);
	DDX_Control(pDX, IDC_LIST5, m_ListBoxPng);
	DDX_Control(pDX, IDC_PICUTRE, m_Picture);
	DDX_Text(pDX, IDC_EDIT1, m_iFrameRate);
}


BEGIN_MESSAGE_MAP(CAnimationTool, CDialog)
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_WM_CLOSE()

	ON_LBN_SELCHANGE(IDC_LIST1, &CAnimationTool::OnListBoxObjSelect)
	ON_LBN_SELCHANGE(IDC_LIST2, &CAnimationTool::OnListBoxStateSelect)
	ON_LBN_SELCHANGE(IDC_LIST4, &CAnimationTool::OnListBoxDir)
	ON_LBN_SELCHANGE(IDC_LIST5, &CAnimationTool::OnListBoxPng)
	
	ON_BN_CLICKED(IDC_BUTTON3, &CAnimationTool::OnPlayBtn)
	ON_BN_KILLFOCUS(IDC_BUTTON3, &CAnimationTool::OnPlayBtnKillFocus)
	ON_EN_SETFOCUS(IDC_EDIT1, &CAnimationTool::OnFrameRateSetFocus)
	ON_BN_CLICKED(IDC_BUTTON5, &CAnimationTool::OnSaveData)
	
	
	
END_MESSAGE_MAP()


// CAnimationTool 메시지 처리기

BOOL CAnimationTool::OnInitDialog()
{
	CDialog::OnInitDialog();

	CFileFind  Find;
	wstring    wstrFilePath = L"../Texture/Unit/";
	int		   iStateCnt(0);
	BOOL       bContinue = Find.FindFile(wstring(wstrFilePath + L"*.*").c_str());

	while (bContinue)
	{
		bContinue = Find.FindNextFile();
		if (Find.IsDirectory())
		{
			if (Find.IsDots())
				continue;

			m_ListBoxObj.AddString(Find.GetFileName().GetString());
			++iStateCnt;
		}
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CAnimationTool::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CDialog::OnTimer(nIDEvent);

	UpdateData(TRUE);

	int iMaxIdx = m_vecCImg.size();
	int iCurIdx = m_ListBoxPng.GetCurSel();
	
	if (iCurIdx == LB_ERR)
		return;

	iCurIdx = ++iCurIdx % iMaxIdx;

	m_ListBoxPng.SetCurSel(iCurIdx);

	CImage SrcImg;
	SrcImg.Attach(*m_vecCImg[iCurIdx]);

	CImage resizedImg;
	int    iWidth  = 200;
	float  fRatio  = (float)iWidth / (float)SrcImg.GetWidth();
	int	   iHeight = SrcImg.GetHeight() * fRatio;

	
	ResizeImage2(SrcImg, iWidth, iHeight, resizedImg);
	m_Picture.SetBitmap(resizedImg);

	SrcImg.Detach();

	UpdateData(FALSE);


}




void CAnimationTool::OnListBoxObjSelect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	KillTimer(1);

	m_ListBoxState.ResetContent();
	m_ListBoxDir.ResetContent();
	m_ListBoxPng.ResetContent();

	CFileFind			Find;

	int iIdx = m_ListBoxObj.GetCurSel();
	if (LB_ERR == iIdx)
		return;
	m_ListBoxObj.GetText(iIdx, m_strObj);
	m_strObj += "/*.*";

	TCHAR szFilePath[MAX_PATH] = L"../Texture/Unit/";
	lstrcat(szFilePath, m_strObj.GetString());

	int iStateCnt(0);
	BOOL		bContinue = Find.FindFile(szFilePath);

	while (bContinue)
	{
		bContinue = Find.FindNextFile();
		if (Find.IsDirectory())
		{
			if (Find.IsDots())
				continue;

			m_ListBoxState.AddString(Find.GetFileName());
			++iStateCnt;
		}
	}

	m_mapFrameRate.clear();

	m_ListBoxState.SetCurSel(0);
	OnListBoxStateSelect();

	UpdateData(FALSE);
}


void CAnimationTool::OnListBoxStateSelect()
{
	UpdateData(TRUE);
	KillTimer(1);

	m_ListBoxDir.ResetContent();
	m_ListBoxPng.ResetContent();

	CFileFind			Find;

	int iIdx = m_ListBoxObj.GetCurSel();
	if (LB_ERR == iIdx)
		return;
	m_ListBoxObj.GetText(iIdx, m_strObj);

	iIdx = m_ListBoxState.GetCurSel();
	if (LB_ERR == iIdx)
		return;
	m_ListBoxState.GetText(iIdx, m_strState);

	TCHAR szFilePath[MAX_PATH] = L"../Texture/Unit/";
	lstrcat(szFilePath, (m_strObj + L"/" + m_strState + L"/*.*").GetString());

	int iDirState(0);
	BOOL		bContinue = Find.FindFile(szFilePath);

	while (bContinue)
	{
		bContinue = Find.FindNextFile();
		if (Find.IsDirectory())
		{
			if (Find.IsDots())
				continue;

			m_ListBoxDir.AddString(Find.GetFileName());
			++iDirState;
		}
	}

	for (int i = 0; i < m_ListBoxState.GetCount(); ++i)
	{
		CString StateKey;
		m_ListBoxState.GetText(i, StateKey);
		m_mapFrameRate.insert({ StateKey, 50 });
		// 이미 값이 들어이ㅣㅆ으면 insert 가 안된다는걸 이용해서 이런식으로 해도 ㅗ디는건가
	}

	std::wstring wstrUnitFilePath = L"../Data/Unit/" + m_strObj + L".dat";
	HANDLE hFile = CreateFile(wstrUnitFilePath.c_str(), GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (INVALID_HANDLE_VALUE != hFile)
	{
		DWORD	dwByte(0);
		for (int i = 0; i < m_ListBoxState.GetCount(); ++i)
		{
			ANIDATA tAniData{};
			ReadFile(hFile, &tAniData, sizeof(ANIDATA), &dwByte, nullptr);
			if (dwByte == 0)
				break;

			//m_mapFrameRate.insert({ tAniData.szState, tAniData.iFrameRate });
			m_mapFrameRate[tAniData.szState] = tAniData.iFrameRate;
		}
		CloseHandle(hFile);
	}

	m_iFrameRate = m_mapFrameRate[m_strState];

	m_ListBoxDir.SetCurSel(0);
	OnListBoxDir();

	UpdateData(FALSE);
}


void CAnimationTool::OnListBoxDir()
{
	KillTimer(1);

	std::for_each(m_vecCImg.begin(), m_vecCImg.end(), Safe_Delete<CImage*>);
	m_vecCImg.clear();

	m_ListBoxPng.ResetContent();

	CFileFind			Find;
	CString m_strObj;
	CString m_strState;
	CString strDir;

	int iIdx = m_ListBoxObj.GetCurSel();
	if (LB_ERR == iIdx)
		return;
	m_ListBoxObj.GetText(iIdx, m_strObj);
	m_strObj += "/";

	iIdx = m_ListBoxState.GetCurSel();
	if (LB_ERR == iIdx)
		return;
	m_ListBoxState.GetText(iIdx, m_strState);
	m_strState += "/";

	iIdx = m_ListBoxDir.GetCurSel();
	if (LB_ERR == iIdx)
		return;
	m_ListBoxDir.GetText(iIdx, strDir);
	strDir += "/*.png";

	std::vector<std::pair<CString, CString>> vecSortBuf;

	TCHAR szFilePath[MAX_PATH] = L"../Texture/Unit/";
	lstrcat(szFilePath, (m_strObj + m_strState + strDir).GetString());

	int iStateCnt(0);
	BOOL		bContinue = Find.FindFile(szFilePath);

	while (bContinue)
	{
		bContinue = Find.FindNextFile();

		if (Find.IsDirectory())
			continue;

		else if (Find.IsDots())
			continue;

		else
		{
			if (Find.IsSystem())
				continue;

			vecSortBuf.push_back({ Find.GetFileName(), Find.GetFilePath() });
			//m_ListBoxPng.AddString(Find.GetFileName());

			//CImage* pImg = new CImage();
			//CString t = Find.GetFilePath();
			//pImg->Load(Find.GetFilePath());
			//m_vecCImg.push_back(pImg);
			//++iStateCnt;
		}
	}

	sort(vecSortBuf.begin(), vecSortBuf.end(), [](auto& src, auto& dst)
		{
			return CompareFileNames2(src.first, dst.first);

		});

	for (auto& str : vecSortBuf)
	{
		CImage* pImg = new CImage();
		pImg->Load(str.second);
		m_vecCImg.push_back(pImg);

		m_ListBoxPng.AddString(str.first);
	}

	m_ListBoxPng.SetCurSel(0);
	OnListBoxPng();

	UpdateData(FALSE);
}


void CAnimationTool::OnListBoxPng()
{
	//UpdateData(TRUE);
	KillTimer(1);

	int iIdx = m_ListBoxPng.GetCurSel();
	if (iIdx == LB_ERR)
		return;

	// 형님 여긴 일부러 resize 안하긴 했습니다
	// 원본 크기도 보고싶어서 냅두긴했는데 고치셔도 상관은 없습니다요
	m_Picture.SetBitmap(*m_vecCImg[iIdx]);

	UpdateData(FALSE);
}


void CAnimationTool::OnDestroy()
{
	CDialog::OnDestroy();

	std::for_each(m_vecCImg.begin(), m_vecCImg.end(), Safe_Delete<CImage*>);
	m_vecCImg.clear();
}


void CAnimationTool::OnPlayBtn()
{
	UpdateData(TRUE);

	m_ListBoxPng.SetCurSel(0);
	m_iFrameRate = max(m_iFrameRate, 50);

	int iIdx = m_ListBoxState.GetCurSel();
	CString strState;
	m_ListBoxState.GetText(iIdx, strState);
	m_mapFrameRate[strState] = m_iFrameRate;

	UINT_PTR timer = SetTimer(1, m_iFrameRate, NULL);
	if (0 == timer)
		AfxMessageBox(_T("Failed to create timer"));
	
	UpdateData(FALSE);
}


void CAnimationTool::OnPlayBtnKillFocus()
{
	KillTimer(1);
}


void CAnimationTool::OnFrameRateSetFocus()
{
	KillTimer(1);
}

void CAnimationTool::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CDialog::OnOK();
	KillTimer(1);
}


void CAnimationTool::OnSaveData()
{
	CString strObj;
	int iIdx = m_ListBoxObj.GetCurSel();
	if (iIdx == LB_ERR)
		return;
	m_ListBoxObj.GetText(iIdx, strObj);

	std::wstring wstrFilePath = L"../Data/Unit/";
	wstrFilePath += strObj + L".dat";
	HANDLE hFile = CreateFile(wstrFilePath.c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

	if (INVALID_HANDLE_VALUE == hFile)
		return;

	DWORD	dwByte(0);
	for (auto& iter : m_mapFrameRate)
	{
		ANIDATA tAniData{};
		lstrcpy(tAniData.szState, iter.first.GetString());
		tAniData.iFrameRate = iter.second;

		WriteFile(hFile, &tAniData, sizeof(ANIDATA), &dwByte, nullptr);
	}

	CloseHandle(hFile);
}




void CAnimationTool::OnClose()
{
	CDialog::OnClose();
	KillTimer(1);
}


int ExtractNumber2(const CString& str)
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

bool CompareFileNames2(const CString& a, const CString& b)
{
	int numA = ExtractNumber2(a);
	int numB = ExtractNumber2(b);

	if (numA == numB)
	{
		return a.CompareNoCase(b) < 0; // 숫자가 같으면 알파벳 순서로 비교
	}

	return numA < numB; // 숫자 순서로 비교
}