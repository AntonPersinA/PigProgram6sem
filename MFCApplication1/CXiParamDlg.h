#pragma once
#include "afxdialogex.h"
#include "Enums.h"

// Диалоговое окно CXiParamDlg

class CXiParamDlg : public CDialog
{
	DECLARE_DYNAMIC(CXiParamDlg)

public:
	CXiParamDlg(CWnd* pParent = nullptr);   // стандартный конструктор
	virtual ~CXiParamDlg();

	void SetMethodFromInt(int value) {
		m_method = IntToMethod(value);
	}

	int GetMethodAsInt() const {
		return MethodToInt(m_method);
	}

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG3 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // поддержка DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	double m_p0;
	int m_k0;
	double m_p1;
	int m_k1;
	int m_nBin;
	int m_nPVal;
	GenerationMethod m_method;
};
