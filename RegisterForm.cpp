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
	DDX_Control(pDX, IDC_COMBO_ROLE_REGISTER, roleCombo);
}


BEGIN_MESSAGE_MAP(RegisterForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &RegisterForm::OnBnClickedButton1)
END_MESSAGE_MAP()


// RegisterForm 消息处理程序
BOOL RegisterForm::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 初始化角色ComboBox
	roleCombo.AddString(_T("学生"));
	roleCombo.AddString(_T("老师"));
	roleCombo.AddString(_T("管理员"));
	roleCombo.SetCurSel(0); // 默认选择学生

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}



//注册共
void RegisterForm::OnBnClickedButton1()
{


	// TODO: 在此添加控件通知处理程序代码
    UpdateData(TRUE);
    if (in_user.IsEmpty() || in_pass1.IsEmpty() || in_pass2.IsEmpty()) {
        MessageBox(_T("用户名或密码不能为空！"), L"注册失败！");
        return;
    }
    if (in_pass1.Compare(in_pass2) != 0) {
        MessageBox(_T("两次输入的密码不一致！"), L"注册失败！");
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
    string pass = CT2CA(in_pass1);


    this->db = new Database();
    if (db->insertUser(name, pass, role)) {
        MessageBox(_T("注册成功！"), L"提示！");
        // 注册成功后清空输入框
        in_user = _T("");
        in_pass1 = _T("");
        in_pass2 = _T("");
        UpdateData(FALSE);
    }
    else {
        MessageBox(_T("注册失败，信息写入数据库出错！"));
    }
}