#pragma once
#include "afxdialogex.h"
#include"manager.h"

// stuSEAForm 对话框

class stuSEAForm : public CDialogEx
{
	DECLARE_DYNAMIC(stuSEAForm)

public:
	stuSEAForm(Manager* mn,CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~stuSEAForm();

	Manager* m;

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SEA };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	CString name;
	CString _id;
	CString sex;
	CString age;
	CString major;
};
