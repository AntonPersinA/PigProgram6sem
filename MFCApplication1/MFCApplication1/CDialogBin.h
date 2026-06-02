#pragma once
#include "afxdialogex.h"
#include "Enums.h"

// Диалоговое окно CDialogBin

class CDialogBin : public CDialog
{
	DECLARE_DYNAMIC(CDialogBin)

public:
	CDialogBin(CWnd* pParent = nullptr);   // стандартный конструктор
	virtual ~CDialogBin();

	void SetMethodFromInt(int value) {
		m_method = IntToMethod(value);
	}

	int GetMethodAsInt() const {
		return MethodToInt(m_method);
	}

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG2 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // поддержка DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	double m_P;
	int m_Num_Exp;
	int m_Sample_Size;
	GenerationMethod m_method;
};
