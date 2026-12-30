// Menu.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "Menu.h"
#include "TabSheet.h"
#include "stuAddForm.h"

// Menu 对话框

IMPLEMENT_DYNAMIC(Menu, CDialogEx)

Menu::Menu(Manager *menu_m, CWnd* pParent /*=nullptr*/)
	: m(*menu_m),CDialogEx(IDD_MENU, pParent){

}

Menu::~Menu()
{
}

void Menu::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB1, menu_tab);


}


BEGIN_MESSAGE_MAP(Menu, CDialogEx)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1, &Menu::OnTcnSelchangeTab1)
END_MESSAGE_MAP()


// Menu 消息处理程序

BOOL Menu::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码
	menu_tab.AddPage(TEXT("添加学生"), form1, IDD_ADD);
	menu_tab.AddPage(TEXT("删除学生"), form2, IDD_DEL);
	menu_tab.AddPage(TEXT("查询学生"), form3, IDD_SEA);
	menu_tab.AddPage(TEXT("修改学生"), form4, IDD_MOD);

	menu_tab.Show();

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}


void Menu::OnTcnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
}
