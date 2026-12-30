// LoginForm.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "LoginForm.h"
#include "user.h"
#include "Menu.h"
#include "resource.h"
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
	DDX_Control(pDX, IDC_COMBO_ROLE_LOGIN, roleCombo);
}


BEGIN_MESSAGE_MAP(LoginForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &LoginForm::OnBnClickedButton1)
	ON_EN_CHANGE(IDC_EDIT1, &LoginForm::OnEnChangeEdit1)
	ON_EN_CHANGE(IDC_EDIT2, &LoginForm::OnEnChangeEdit2)
	ON_CBN_SELCHANGE(IDC_COMBO1, &LoginForm::OnCbnSelchangeCombo1)
END_MESSAGE_MAP()

BOOL LoginForm::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 初始化角色ComboBox
	roleCombo.AddString(_T("学生"));
	roleCombo.AddString(_T("老师"));
	roleCombo.AddString(_T("管理员"));
	roleCombo.SetCurSel(0); // 默认选择学生

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}



// LoginForm 消息处理程序
void LoginForm::OnBnClickedButton1()
{
    UpdateData(TRUE);
    if (in_user.IsEmpty() || in_pass.IsEmpty()) {
        MessageBox(_T("用户名或密码不能为空！"), L"登录失败！");
        return;
    }

    // 获取选择的角色
    int sel = roleCombo.GetCurSel();
    CString roleStr;
    roleCombo.GetLBText(sel, roleStr);

    // 创建数据库对象获取映射后的角色值
    Database tempDb;
    string role = tempDb.mapRoleToDbValue(roleStr);

    string name = CT2CA(in_user);
    string pass = CT2CA(in_pass);

    // 根据角色创建不同类型的用户
    User* user = nullptr;
    if (role == "老师" || role == "管理员") {
        user = new Manager(name, pass, role);
    }
    else {
        user = new User(name, pass, role);
    }

    user->db.connect();
    if (user->login(role)) {
        // 根据角色决定跳转界面
        if (role == "teacher") {  // 修改这里，使用英文角色名
            int nRet = MessageBox(_T("登陆成功！"), L"提示！", MB_OK);
            if (IDOK == nRet) {
                // 跳转到Menu界面
                CDialog* pNewDialog = new Menu((Manager*)user);
                pNewDialog->DoModal();
                delete pNewDialog;
            }
        }
        else if (role == "admin") {  // 修改这里，使用英文角色名
            // 跳转到IDD_DIALOG2界面
            CDialog* pNewDialog = new CDialog(IDD_DIALOG2);
            pNewDialog->DoModal();
            delete pNewDialog;
        }
        else {
            // 学生角色提示无权限
            MessageBox(_T("暂无权限访问此系统！"), L"提示！");
        }
    }
    else {
        MessageBox(_T("用户名、密码或角色错误！"), L"登录失败！");
    }
    delete user;
}
	

	// TODO: 在此添加控件通知处理程序代码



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

void LoginForm::OnCbnSelchangeCombo1()
{
	// TODO: 在此添加控件通知处理程序代码
}
