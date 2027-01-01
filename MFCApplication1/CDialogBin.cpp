// CDialogBin.cpp: файл реализации
//


#include "pch.h"
#include "MFCApplication1.h"
#include "afxdialogex.h"
#include "CDialogBin.h"


// Диалоговое окно CDialogBin

IMPLEMENT_DYNAMIC(CDialogBin, CDialog)

CDialogBin::CDialogBin(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG2, pParent)
	, m_P(0)
	, m_Num_Exp(0)
	, m_Sample_Size(0)
	, m_method(GenerationMethod::Bernoulli)
{

}

CDialogBin::~CDialogBin()
{
}

void CDialogBin::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, ID_SET_P, m_P);
	DDV_MinMaxDouble(pDX, m_P, 0, 1);
	DDX_Text(pDX, ID_SET_NUM_EXP, m_Num_Exp);
	DDV_MinMaxInt(pDX, m_Num_Exp, 1, 100);
	DDX_Text(pDX, ID_SET_SAMPLE_SIZE, m_Sample_Size);
	DDV_MinMaxInt(pDX, m_Sample_Size, 1, 1000000000);

	int tempMethod = GetMethodAsInt();
	DDX_Radio(pDX, IDC_RADIO_BERNUOLLI, tempMethod);
	DDV_MinMaxInt(pDX, tempMethod, 0, 1);
	SetMethodFromInt(tempMethod);
}


BEGIN_MESSAGE_MAP(CDialogBin, CDialog)
END_MESSAGE_MAP()


// Обработчики сообщений CDialogBin
