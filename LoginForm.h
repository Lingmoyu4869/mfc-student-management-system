#pragma once
#include "afxdialogex.h"


// LoginForm 对话框

class LoginForm : public CDialogEx
{
	DECLARE_DYNAMIC(LoginForm)

public:
	LoginForm(CWnd* pParent = nullptr);   // 标准构造函数
	CComboBox roleCombo; // 角色选择ComboBox
	virtual ~LoginForm();
	virtual BOOL OnInitDialog();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LOGIN };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnEnChangeEdit1();
	afx_msg void OnEnChangeEdit2();
	CString in_user, in_pass;
	afx_msg void OnCbnSelchangeCombo1();
};
