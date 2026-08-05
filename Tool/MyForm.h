#pragma once

#include "UnitTool.h"
#include "ObjTool.h"
#include "CPathFind.h"
#include "CMapTool.h"
#include "CTileTool.h"
#include "CAnimationTool.h"

class CMyForm : public CFormView
{
	DECLARE_DYNCREATE(CMyForm)

protected:
	CMyForm();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CMyForm();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MYFORM };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg void OnUnitTool();
	afx_msg void OnObjTool();
	afx_msg void OnPathFind();
	afx_msg void OnMapTool();
	afx_msg void OnSaveButton();
	afx_msg void OnTileToolClick();
	afx_msg void onCheckBoxClick();
	afx_msg void OnLoadButton();
	afx_msg void OnAnimationButtonClick();

public:
	CFont		   m_Font;
	CUnitTool	   m_UnitTool;
	CObjTool	   m_ObjTool;
	CPathFind	   m_PathFind;
	CMapTool	   m_MapTool;
	CTileTool	   m_TileTool;
	CButton		   m_Check;
	CAnimationTool m_AnimationTool;
	
	
	
};


