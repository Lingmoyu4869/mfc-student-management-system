// LoginForm.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "LoginForm.h"
#include "user.h"
#include "Menu.h"
#include <iostream>
using namespace std;
// LoginForm 对话框

IMPLEMENT_DYNAMIC(LoginForm, CDialogEx)

LoginForm::LoginForm(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_LOGIN, pParent)
{

}

LoginForm::~LoginForm()
{
}

void LoginForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, in_user);
	DDX_Text(pDX, IDC_EDIT2, in_pass);
}


BEGIN_MESSAGE_MAP(LoginForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &LoginForm::OnBnClickedButton1)
	ON_EN_CHANGE(IDC_EDIT1, &LoginForm::OnEnChangeEdit1)
	ON_EN_CHANGE(IDC_EDIT2, &LoginForm::OnEnChangeEdit2)
END_MESSAGE_MAP()


// LoginForm 消息处理程序
void LoginForm::OnBnClickedButton1()
{
	
	UpdateData(TRUE);
	if (in_user.IsEmpty() || in_pass.IsEmpty()) {
		MessageBox(_T("用户名或密码不能为空！"), L"登录失败！");
	}
	else {

		string name = CT2CA(in_user);
		string pass = CT2CA(in_pass);
		/*User *u = new User(name,pass);
		u->db.connect();*/
		Manager* m = new Manager(name, pass);
		m->db.connect();
		if (m->login()) {
			int nRet = MessageBox(_T("登陆成功！"), L"提示！", MB_OK);
			if (IDOK == nRet) {
				/*EndDialog(IDD_LOGIN);
				EndDialog(IDD_MFCAPPLICATION2_DIALOG);*/

				::SendMessage(m_pParentWnd->m_hWnd, WM_CLOSE, 0, 0);
				CDialogEx::OnClose();
				GetParent()->DestroyWindow();

				CDialog* pNewDialog = new Menu(m);
				pNewDialog->DoModal();
				delete pNewDialog;
			}
			//CWnd* pParent = GetParent(); // 获取父窗口指针（如果有的话）
			//if (pParent) {
			//	pParent->SendMessage(WM_COMMAND, IDD_MENU, NULL); // 假设ID_MYNEWDIALOG是用于创建新对话框的命令ID
			//}
			
		}
		else {
			MessageBox(_T("用户名或密码错误！"), L"登录失败！");
		}
	}

	// TODO: 在此添加控件通知处理程序代码
}


void LoginForm::OnEnChangeEdit1()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialogEx::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。

	// TODO:  在此添加控件通知处理程序代码
}


void LoginForm::OnEnChangeEdit2()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialogEx::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。

	// TODO:  在此添加控件通知处理程序代码
}
