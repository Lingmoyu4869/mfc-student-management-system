// stuSEAForm.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "stuSEAForm.h"


// stuSEAForm 对话框

IMPLEMENT_DYNAMIC(stuSEAForm, CDialogEx)

stuSEAForm::stuSEAForm(Manager* mn,CWnd* pParent /*=nullptr*/)
	:m(mn), CDialogEx(IDD_SEA, pParent)
	, name(_T(""))
	, _id(_T(""))
	, sex(_T(""))
	, age(_T(""))
	, major(_T(""))
{

}

stuSEAForm::~stuSEAForm()
{
}

void stuSEAForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, name);
	DDX_Text(pDX, IDC_EDIT4, _id);
	DDX_Text(pDX, IDC_EDIT5, sex);
	DDX_Text(pDX, IDC_EDIT6, age);
	DDX_Text(pDX, IDC_EDIT7, major);
}


BEGIN_MESSAGE_MAP(stuSEAForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &stuSEAForm::OnBnClickedButton1)
END_MESSAGE_MAP()


// stuSEAForm 消息处理程序


//根据编号查询到数据结果 并且将其他空间设置为该值

void stuSEAForm::OnBnClickedButton1()
{
    // 从界面获取学号
    UpdateData(TRUE); // 将界面数据更新到成员变量


    // 将CString转换为std::string
    std::string id = CT2A(_id);

    // 创建数据库对象并查询学生信息
    Database db;
    Student* stu = db.SearchStuById(id);

    if (stu) {
        // 查询成功，将数据更新到界面控件
        name = CString(stu->name.c_str());
        sex = CString(stu->sex.c_str());
        age.Format(_T("%d"), stu->age);
        major = CString(stu->major.c_str());

        UpdateData(FALSE); // 将成员变量数据更新到界面

        // 释放内存
        delete stu;

        MessageBox(_T("查询成功"), _T("提示"), MB_ICONINFORMATION);
    }
    else {
        // 查询失败
        MessageBox(_T("未找到该学生信息"), _T("提示"), MB_ICONWARNING);
    }
}