#pragma once
#include "afxwin.h"
#include <atlimage.h>


// CMapTool 대화 상자입니다.

class CObjTool : public CDialog
{
	DECLARE_DYNAMIC(CObjTool)

public:
	CObjTool(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CObjTool();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_OBJTOOL };
#endif

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	void		Horizontal_Scroll();

public:
	afx_msg void OnListBox();
	afx_msg void OnDropFiles(HDROP hDropInfo);
	afx_msg void OnDestroy();
	//afx_msg void OnSaveData();
	afx_msg void OnListBox2();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnDeleteButton();
	afx_msg void OnUpdateData();
	afx_msg void OnLbnSelchangeList3();

	CListBox m_ListBox;
	CListBox m_ListBox2;
	CListBox m_ListBox3;
	CStatic m_Picture;

	map<CString, CImage*>		m_ObjPngImg;
	int		m_iDrawId;
	int     m_iIndex;

	

public:

	void  RecursiveFileFind(const CString& path, CListBox* pListBox);

	//int  ExtractNumber(const CString& str);
	//bool CompareFileNames(const CString& a, const CString& b);

  
private:
	vector<CString>   m_vObjlist; 
	CString			  m_strFindName;

public:
	afx_msg void OnLbnDblclkList2();


public:

	CString  m_wstrObjKey;
	CString  m_wstrStateKey;
	int		 m_iCnt;

	


	float m_fObjPosX;
	float m_fObjPosY;

};
