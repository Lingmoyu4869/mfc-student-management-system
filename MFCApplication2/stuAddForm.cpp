// stuAddForm.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "stuAddForm.h"
#include "student.h"

// stuAddForm 对话框

IMPLEMENT_DYNAMIC(stuAddForm, CDialogEx)

stuAddForm::stuAddForm(Manager* mn,CWnd* pParent /*=nullptr*/)
	: m(mn), CDialogEx(IDD_ADD, pParent)
{

}

stuAddForm::~stuAddForm()
{
}

void stuAddForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, in_name);
	DDX_Text(pDX, IDC_EDIT4, in_id);
	DDX_Text(pDX, IDC_EDIT5, in_sex);
	DDX_Text(pDX, IDC_EDIT6, in_age);
	DDX_Text(pDX, IDC_EDIT7, in_major);
}


BEGIN_MESSAGE_MAP(stuAddForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &stuAddForm::OnBnClickedButton1)
END_MESSAGE_MAP()


// stuAddForm 消息处理程序


void stuAddForm::OnBnClickedButton1()
{
	UpdateData(TRUE);
	if (in_name.IsEmpty() || in_id.IsEmpty() || in_sex.IsEmpty()||in_age.IsEmpty()||in_major.IsEmpty()) {
		MessageBox(_T("学生信息不能为空！"), L"添加失败！");
	}
	else {
		string name = CT2CA(in_name);
		string id = CT2CA(in_id);
		string sex = CT2CA(in_sex);
		int age = _ttoi(in_age);
		string major = CT2CA(in_major);
		Student t(name, id, sex, age, major);
		m->AddStudent(&t);
		MessageBox(_T("添加成功"), L"提示！");
	}
	// TODO: 在此添加控件通知处理程序代码
}
