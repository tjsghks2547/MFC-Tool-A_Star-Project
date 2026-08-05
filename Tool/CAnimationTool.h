#pragma once
#include "afxdialogex.h"
#include "Include.h"



typedef struct tagAnimationData
{
	TCHAR szState[50];
	int   iFrameRate;
}ANIDATA;



// CAnimationTool 대화 상자
class CAnimationTool : public CDialog
{
	DECLARE_DYNAMIC(CAnimationTool)

public:
	CAnimationTool(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CAnimationTool();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CAnimationTool };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	afx_msg void OnListBoxObjSelect();
	afx_msg void OnListBoxStateSelect();
	afx_msg void OnListBoxDir();
	afx_msg void OnListBoxPng();
	afx_msg void OnPlayBtn();
	afx_msg void OnPlayBtnKillFocus();
	afx_msg void OnFrameRateSetFocus();
	afx_msg void OnSaveData();
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT_PTR nIDEvent);


public: // mfc 변수들 
	CListBox m_ListBoxObj;
	CListBox m_ListBoxState;
	CListBox m_ListBoxDir;
	CListBox m_ListBoxPng;
	CStatic m_Picture;
	int m_iFrameRate;

public: // 직접 만들어서 사용할 변수 선언
	CString			   m_strObj;
	CString			   m_strState;
	CString			   m_strDir;
	CString			   m_strFile;

	vector<CImage*>	   m_vecCImg;
	map<CString, int>  m_mapFrameRate;
	

};
