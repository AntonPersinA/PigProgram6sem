// CXiParamDlg.cpp: файл реализации
//


#include "pch.h"
#include "MFCApplication1.h"
#include "afxdialogex.h"
#include "CXiParamDlg.h"


// Диалоговое окно CXiParamDlg

IMPLEMENT_DYNAMIC(CXiParamDlg, CDialog)

CXiParamDlg::CXiParamDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG3, pParent)
	, m_p0(0)
	, m_k0(0)
	, m_p1(0)
	, m_k1(0)
	, m_nBin(0)
	, m_nPVal(0)
	, m_method(GenerationMethod::Bernoulli)
{

}

CXiParamDlg::~CXiParamDlg()
{
}

void CXiParamDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, ID_SET_P, m_p0);
	DDV_MinMaxDouble(pDX, m_p0, 0, 1);
	DDX_Text(pDX, ID_SET_P3, m_k0);
	DDV_MinMaxInt(pDX, m_k0, 1, 100);
	DDX_Text(pDX, ID_SET_P2, m_p1);
	DDV_MinMaxDouble(pDX, m_p1, 0, 1);
	DDX_Text(pDX, ID_SET_P4, m_k1);
	DDV_MinMaxInt(pDX, m_k1, 1, 100);
	DDX_Text(pDX, ID_SET_NUM_EXP, m_nBin);
	DDV_MinMaxInt(pDX, m_nBin, 1, 10000);
	DDX_Text(pDX, ID_SET_SAMPLE_SIZE, m_nPVal);
	DDV_MinMaxInt(pDX, m_nPVal, 1, 100000);

	int tempMethod = GetMethodAsInt();
	DDX_Radio(pDX, IDC_RADIO_BERNUOLLI, tempMethod);
	SetMethodFromInt(tempMethod);
}


BEGIN_MESSAGE_MAP(CXiParamDlg, CDialog)
END_MESSAGE_MAP()


// Обработчики сообщений CXiParamDlg
