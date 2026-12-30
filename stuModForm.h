#pragma once
#include "afxdialogex.h"

#include"manager.h"
// stuModForm 对话框

class stuModForm : public CDialogEx
{
	DECLARE_DYNAMIC(stuModForm)

public:
	stuModForm(Manager* mn,CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~stuModForm();
	Manager* m;

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MOD };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CString _id;
	CString name;
	CString sex;
	CString age;
	CString major;

	afx_msg void OnBnClickedButton1();
};
