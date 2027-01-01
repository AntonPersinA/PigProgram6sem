// CPowerParamDlg.cpp: файл реализации
//


#include "pch.h"
#include "MFCApplication1.h"
#include "afxdialogex.h"
#include "CPowerParamDlg.h"


// Диалоговое окно CPowerParamDlg

IMPLEMENT_DYNAMIC(CPowerParamDlg, CDialogEx)

CPowerParamDlg::CPowerParamDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
	, m_p0(0)
	, m_k0(0)
	, m_p1(0)
	, m_k1(0)
	, m_nBin_min(0)
	, m_nBin_max(0)
	, m_nStep(0)
	, m_alpha(0)
	, m_N_p_val(0)
	, m_method(GenerationMethod::Bernoulli)
{

}

CPowerParamDlg::~CPowerParamDlg()
{
}

void CPowerParamDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, ID_SET_P, m_p0);
	DDV_MinMaxDouble(pDX, m_p0, 0, 1);
	DDX_Text(pDX, ID_SET_P3, m_k0);
	DDV_MinMaxInt(pDX, m_k0, 1, 100);
	DDX_Text(pDX, ID_SET_P2, m_p1);
	DDV_MinMaxDouble(pDX, m_p1, 0, 1);
	DDX_Text(pDX, ID_SET_P4, m_k1);
	DDV_MinMaxInt(pDX, m_k1, 1, 100);
	DDX_Text(pDX, ID_SET_NUM_EXP, m_nBin_min);
	DDV_MinMaxInt(pDX, m_nBin_min, 1, 10000);
	DDX_Text(pDX, ID_SET_NUM_EXP2, m_nBin_max);
	DDV_MinMaxInt(pDX, m_nBin_max, m_nBin_min, 10000);
	DDX_Text(pDX, ID_SET_SAMPLE_SIZE2, m_nStep);
	DDV_MinMaxInt(pDX, m_nStep, 1, 1000);
	DDX_Text(pDX, ID_SET_SAMPLE_SIZE3, m_alpha);
	DDV_MinMaxDouble(pDX, m_alpha, 0, 1);
	DDX_Text(pDX, ID_SET_SAMPLE_SIZE, m_N_p_val);
	DDV_MinMaxInt(pDX, m_N_p_val, 1, 1000000);

	int tempMethod = GetMethodAsInt();
	DDX_Radio(pDX, IDC_RADIO_BERNUOLLI, tempMethod);
	SetMethodFromInt(tempMethod);
}


BEGIN_MESSAGE_MAP(CPowerParamDlg, CDialogEx)
END_MESSAGE_MAP()


// Обработчики сообщений CPowerParamDlg
