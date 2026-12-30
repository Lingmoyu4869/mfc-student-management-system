#pragma once
#include "afxdialogex.h"
#include "TabSheet.h"
#include "stuAddForm.h"
#include "manager.h"

// Menu 对话框

class Menu : public CDialogEx
{
	DECLARE_DYNAMIC(Menu)

public:
	Menu(Manager *menu_m,CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~Menu();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MENU };
#endif

protected:
	HICON m_hIcon;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
public:
	CTabSheet menu_tab;
	Manager m;
	stuAddForm *form1 = new stuAddForm(&m);
};