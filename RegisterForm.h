#pragma once
#include "afxdialogex.h"
#include"database.h"

// RegisterForm 对话框

class RegisterForm : public CDialogEx
{
	DECLARE_DYNAMIC(RegisterForm)
	

public:
	RegisterForm(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~RegisterForm();
	virtual BOOL OnInitDialog();
	CString in_user, in_pass1, in_pass2;
	CComboBox roleCombo; // 角色选择ComboBox


	//定义数据库变量
	Database *db;


// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_REGISTER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
};
