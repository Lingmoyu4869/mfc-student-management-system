#pragma once
#include "afxdialogex.h"
#include "manager.h"

// stuAddForm 对话框

class stuAddForm : public CDialogEx
{
	DECLARE_DYNAMIC(stuAddForm)

public:
	stuAddForm(Manager* mn,CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~stuAddForm();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	Manager* m;
	CString in_name, in_id, in_sex, in_age, in_major;
	CEdit id_Edit;
	CEdit age_Edit;
	CEdit name_Edit;
	CEdit sex_Edit;
	CEdit major_edit;
};
