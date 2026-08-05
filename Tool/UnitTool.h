#pragma once
#include "afxwin.h"

#include "Include.h"


class CUnitTool : public CDialog
{
	DECLARE_DYNAMIC(CUnitTool)

public:
	CUnitTool(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CUnitTool();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_UNITTOOL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnListBox();
	afx_msg void OnAdd();
	afx_msg void OnDestroy();
	virtual BOOL OnInitDialog();
	afx_msg void OnSearchData();
	afx_msg void OnDeleteData();
	afx_msg void OnSaveData();
	afx_msg void OnLoadData();
public:
	CString m_strTest;
	CString m_strCopy;

		// value
	CString m_strName;
	int m_iHp;
	int m_iAttack;

	CString m_strFindName;


public:	// control
	CListBox m_ListBox;
	CButton m_Radio[3];
	CButton m_Check[3];
	CButton m_Bitmap;

public:
	map<CString, UNITDATA*>		m_mapUnitData;	
	
};

// 저장, 삭제, 검색, 불러오기 

// 삭제 : 리스트 박스에서 마우스로 선택한 목록을 삭제
// 검색 : 에디트 컨트롤을 이용하여 입력한 문자열과 일치하는 리스트 박스 목록의 셀이 선택되어지도록 만든다.
// 저장, 불러오기