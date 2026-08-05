#pragma once
#include "afxdialogex.h"
// CMapTool 대화 상자

class CMapTool : public CDialog
{
	DECLARE_DYNAMIC(CMapTool)

public:
	CMapTool(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CMapTool();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CMapTool };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();



public:
	afx_msg void OnListBox();
	afx_msg void OnMakeMapButton(); // 맵 생성 버튼

	map<CString, CImage*>		m_MapPngImg;
	CStatic						m_Picture;
	CListBox					m_ListBox;
	
	
	CString					    m_StrFindName;

	

	int m_iTileX;
	int m_iTileY;
	afx_msg void OnOkButton();
};
