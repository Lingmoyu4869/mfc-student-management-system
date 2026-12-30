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
	DDX_Control(pDX, IDC_EDIT4, id_Edit);
	DDX_Control(pDX, IDC_EDIT6, age_Edit);
	DDX_Control(pDX, IDC_EDIT1, name_Edit);
	DDX_Control(pDX, IDC_EDIT5, sex_Edit);
	DDX_Control(pDX, IDC_EDIT7, major_edit);
}


BEGIN_MESSAGE_MAP(stuAddForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &stuAddForm::OnBnClickedButton1)
END_MESSAGE_MAP()


// stuAddForm 消息处理程序


void stuAddForm::OnBnClickedButton1()
{
	UpdateData(TRUE);
	Database db;
	if (in_name.IsEmpty() || in_id.IsEmpty() || in_sex.IsEmpty()||in_age.IsEmpty()||in_major.IsEmpty()) {
		MessageBox(_T("学生信息不能为空！"), L"添加失败！");
	}
	else {
		string name = CT2CA(in_name);
		string id = CT2CA(in_id);
		string sex = CT2CA(in_sex);
		int age = _ttoi(in_age);
		string major = CT2CA(in_major);


		//1.判断学号是否已经存在
		if (db.SearchStuById(id)) {
			//学号已经存在
			MessageBox(_T("学号已经存在"), L"提示");
			//清空学号栏
			this->id_Edit.SetWindowText(_T(""));
		}
		else if (age <= 0) {
			MessageBox(_T("年龄不能为负数"), L"提示");
			//清空学号栏
			this->age_Edit.SetWindowText(_T(""));
		}
		else if (sex != "男" && sex != "女") {
			MessageBox(_T("性别非法"), L"提示");
			//清空学号栏
			this->age_Edit.SetWindowText(_T(""));
		}
		else {
			Student t(name, id, sex, age, major);
			m->AddStudent(&t);
			MessageBox(_T("添加成功"), L"提示！");
			//清除所有的编辑框
			this->id_Edit.SetWindowText(_T(""));
			this->age_Edit.SetWindowText(_T(""));
			this->name_Edit.SetWindowText(_T(""));
			this->sex_Edit.SetWindowText(_T(""));
			this->major_edit.SetWindowText(_T(""));
		}
	}
	// TODO: 在此添加控件通知处理程序代码
}
