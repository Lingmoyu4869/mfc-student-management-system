// RegisterForm.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "RegisterForm.h"


// RegisterForm 对话框

IMPLEMENT_DYNAMIC(RegisterForm, CDialogEx)

RegisterForm::RegisterForm(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_REGISTER, pParent)
{

}

RegisterForm::~RegisterForm()
{
}

void RegisterForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, in_user);
	DDX_Text(pDX, IDC_EDIT2, in_pass1);
	DDX_Text(pDX, IDC_EDIT3, in_pass2);
}


BEGIN_MESSAGE_MAP(RegisterForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &RegisterForm::OnBnClickedButton1)
END_MESSAGE_MAP()


// RegisterForm 消息处理程序


void RegisterForm::OnBnClickedButton1()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(TRUE);
	if (in_user.IsEmpty() || in_pass1.IsEmpty() || in_pass2.IsEmpty()) {
		MessageBox(_T("用户名或密码不能为空！"), L"注册失败！");
	}
	else if (in_pass1.Compare(in_pass2)) {
		MessageBox(_T("两次输入的密码不一致！"), L"注册失败！");
	}
	else {
		MessageBox(_T("注册成功！"), L"提示！");
	}
}
