#pragma once
#include "afxdialogex.h"
#include "manager.h"
// stuDelForm 对话框

class stuDelForm : public CDialogEx
{
	DECLARE_DYNAMIC(stuDelForm)

public:
	stuDelForm(Manager* mn ,CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~stuDelForm();

	Manager* m;


// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DEL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnStnClickedage();
	CString name;
	CString _id;
	CString sex;
	CString age;
	CString major;
	afx_msg void OnBnClickedButton1();
};
