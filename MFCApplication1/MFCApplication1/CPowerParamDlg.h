#pragma once
#include "afxdialogex.h"
#include "Enums.h"

// Диалоговое окно CPowerParamDlg

class CPowerParamDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPowerParamDlg)

public:
	CPowerParamDlg(CWnd* pParent = nullptr);   // стандартный конструктор
	virtual ~CPowerParamDlg();

	void SetMethodFromInt(int value) {
		m_method = IntToMethod(value);
	}

	int GetMethodAsInt() const {
		return MethodToInt(m_method);
	}

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // поддержка DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	double m_p0;
	int m_k0;
	double m_p1;
	int m_k1;
	int m_nBin_min;
	int m_nBin_max;
	int m_nStep;
	double m_alpha;
	int m_N_p_val;
	GenerationMethod m_method;
};
