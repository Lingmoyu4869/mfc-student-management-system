// stuModForm.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "stuModForm.h"
#include"manager.h"
#include"database.h"

// stuModForm 对话框

IMPLEMENT_DYNAMIC(stuModForm, CDialogEx)

stuModForm::stuModForm(Manager* mn,CWnd* pParent /*=nullptr*/)
	:m(mn),CDialogEx(IDD_MOD, pParent)
	, _id(_T(""))
	, name(_T(""))
	, sex(_T(""))
	, age(_T(""))
	, major(_T(""))
{

}

stuModForm::~stuModForm()
{
}

void stuModForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT4, _id);
	DDX_Text(pDX, IDC_EDIT1, name);
	DDX_Text(pDX, IDC_EDIT5, sex);
	DDX_Text(pDX, IDC_EDIT6, age);
	DDX_Text(pDX, IDC_EDIT7, major);
}


BEGIN_MESSAGE_MAP(stuModForm, CDialogEx)

	ON_BN_CLICKED(IDC_BUTTON1, &stuModForm::OnBnClickedButton1)
END_MESSAGE_MAP()


// stuModForm 消息处理程序




void stuModForm::OnBnClickedButton1()
{
    UpdateData(TRUE); // 获取编辑框数据

    if (_id.IsEmpty()) {
        MessageBox(_T("学号不能为空"), _T("错误"), MB_ICONERROR);
        return;
    }
    // 转换为std::string
    std::string strId = CT2A(_id.GetBuffer());
    std::string strName = CT2A(name.GetBuffer());
    std::string strSex = CT2A(sex.GetBuffer());
    std::string strAge = CT2A(age.GetBuffer());
    std::string strMajor = CT2A(major.GetBuffer());
    // 校验年龄是否为有效数字
    int nAge = 0;
    nAge = _ttoi(age); // 安全转换年龄
    if (nAge <= 0) {
        MessageBox(_T("年龄不能为负数"), _T("提示"), MB_ICONINFORMATION);
    }
    else if (strSex != "男" && strSex != "女") {
        MessageBox(_T("性别非法"), _T("提示"), MB_ICONINFORMATION);
    }
    Database db;
    Student* pStu = db.SearchStuById(strId);
    if (pStu) {
        // 执行更新操作
        bool bUpdateSuccess = db.UpdateStudent(
            strId,              // 学号
            strName,            // 姓名
            strSex,             // 性别
            nAge,               // 年龄
            strMajor            // 专业
        );
        if (bUpdateSuccess) {
            MessageBox(_T("学生信息更新成功"), _T("提示"), MB_ICONINFORMATION);
            UpdateData(FALSE); // 刷新界面显示

            //清空任务栏
            this->_id.Empty();
            this->name.Empty();
            this->sex.Empty();
            this->age.Empty();
            this->major.Empty();
        }
        else {
            MessageBox(_T("更新失败，请检查数据库连接"), _T("错误"), MB_ICONERROR);
        }
        delete pStu;
    }
    else {
        MessageBox(_T("查无此人，请确认学号是否正确"), _T("提示"), MB_ICONWARNING);
    }
}

