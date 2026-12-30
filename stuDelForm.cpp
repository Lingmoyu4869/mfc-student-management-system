// stuDelForm.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "stuDelForm.h"
#include"database.h"

// stuDelForm 对话框

IMPLEMENT_DYNAMIC(stuDelForm, CDialogEx)

stuDelForm::stuDelForm(Manager* mn,CWnd* pParent /*=nullptr*/)
	:m(mn), CDialogEx(IDD_DEL, pParent)
{

}

stuDelForm::~stuDelForm()
{
}

void stuDelForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_name, name);
	DDX_Text(pDX, IDC_id, _id);
}

void stuDelForm::OnStnClickedage()
{
}


BEGIN_MESSAGE_MAP(stuDelForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &stuDelForm::OnBnClickedButton1)
END_MESSAGE_MAP()


// stuDelForm 消息处理程序



void stuDelForm::OnBnClickedButton1()
{
	//将信息查询出来

	Database* db = new Database();
	UpdateData(TRUE);
	//接收信息
	string Name = CT2CA(name);
	string Id = CT2CA(_id);

	//在数据库中查找
	Student* stu = db->SearchStuByNameAndId(Name, Id);
	if (stu) {
		//显示数据 stu->sex为string sex为Cstring

		 sex = CString(stu->sex.c_str());
		 major = CString(stu->major.c_str());
		 age = CString(age);

		// 更新控件显示
		UpdateData(FALSE); 
		
		//并且删除
		if (db->DelById(Id)) {
			MessageBox(_T("信息删除成功！"));
		}else MessageBox(_T("删除失败！"));
	}
	else {
		MessageBox(_T("删除失败，查无此人！"));

	}

}
