#include "pch.h"
#include "framework.h"
#ifndef SHARED_HANDLERS
#include "MFCApplication1.h"
#endif
#include "MFCApplication1Doc.h"
#include "CDialogBin.h"
#include <propkey.h>
#include "MFCApplication1View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CMFCApplication1Doc, CDocument)

BEGIN_MESSAGE_MAP(CMFCApplication1Doc, CDocument)
    ON_COMMAND(ID_MODEL, &CMFCApplication1Doc::OnModelDialog)
    ON_COMMAND(ID_RECORD_PREV, &CMFCApplication1Doc::OnRegenerateSample)
    ON_COMMAND(ID_XI_REGEN_SAMPLE, &CMFCApplication1Doc::OnXiRegenerateSample)
    ON_COMMAND(ID_XI_SET_PARAM, &CMFCApplication1Doc::OnXiSetParam)
    ON_COMMAND(ID_POWER_SET, &CMFCApplication1Doc::OnPowerSet)
    ON_COMMAND(ID_REGEN_POWER, &CMFCApplication1Doc::OnRegenPower)
END_MESSAGE_MAP()


CMFCApplication1Doc::CMFCApplication1Doc() noexcept
    : m_pSample(nullptr)
    , m_p_levels(nullptr)
    , m_power(nullptr)
    , N_bin(100)
    , N_p_val(10000)
    , Alpha(0.05)
    , BinN_min(50)
    , BinN_max(300)
    , BinN_step(50)
    , m_currentMethod(GenerationMethod::Bernoulli)
    , m_displayMode(DisplayMode::Binomial)
{
    m_nullDistribution.SetParams(0.5, 10);
    m_distribution.SetParams(0.5, 10);
}

CMFCApplication1Doc::~CMFCApplication1Doc()
{
    delete m_pSample;
    delete[] m_p_levels;
    delete[] m_power;
}


void CMFCApplication1Doc::Free()
{
    delete m_pSample;
    delete[] m_p_levels;
    delete[] m_power;
    m_pSample = nullptr;
    m_p_levels = nullptr;
    m_power = nullptr;
}

void CMFCApplication1Doc::CopyFrom(const CMFCApplication1Doc& other)
{
    m_nullDistribution = other.m_nullDistribution;
    m_distribution = other.m_distribution;
    N_bin = other.N_bin;
    N_p_val = other.N_p_val;
    m_histogram = other.m_histogram;
    Alpha = other.Alpha;
    BinN_min = other.BinN_min;
    BinN_max = other.BinN_max;
    BinN_step = other.BinN_step;
    m_currentMethod = other.m_currentMethod;
    m_displayMode = other.m_displayMode;

    if (other.m_pSample) {
        switch (m_currentMethod) {
        case GenerationMethod::Bernoulli:
            m_pSample = new SampleBernulli(*dynamic_cast<SampleBernulli*>(other.m_pSample));
            break;
        case GenerationMethod::InverseFunction:
            m_pSample = new SampleTable(*dynamic_cast<SampleTable*>(other.m_pSample));
            break;
        }
    }
    else {
        m_pSample = nullptr;
    }

    if (other.m_p_levels && N_p_val > 0) {
        m_p_levels = new double[N_p_val];
        for (int i = 0; i < N_p_val; ++i) {
            m_p_levels[i] = other.m_p_levels[i];
        }
    }
    else {
        m_p_levels = nullptr;
    }
    if (other.m_power) {
        m_power = new double[other.GetPowerNPoints()];
        for (int i = 0; i < other.GetPowerNPoints(); ++i) {
            m_power[i] = other.m_power[i];
        }
    }
    else {
        m_power = nullptr;
    }
}

void CMFCApplication1Doc::MoveFrom(CMFCApplication1Doc&& other) noexcept
{
    m_nullDistribution = std::move(other.m_nullDistribution);
    m_distribution = std::move(other.m_distribution);
    m_pSample = other.m_pSample;
    m_histogram = std::move(other.m_histogram);
    m_p_levels = other.m_p_levels;
    m_power = other.m_power;
    N_bin = other.N_bin;
    N_p_val = other.N_p_val;
    Alpha = other.Alpha;
    BinN_min = other.BinN_min;
    BinN_max = other.BinN_max;
    BinN_step = other.BinN_step;
    m_currentMethod = other.m_currentMethod;
    m_displayMode = other.m_displayMode;

    other.m_pSample = nullptr;
    other.m_p_levels = nullptr;
    other.m_power = nullptr;
}

std::mt19937 CMFCApplication1Doc::m_gen(static_cast<unsigned int>(
    std::chrono::steady_clock::now().time_since_epoch().count()));

CMFCApplication1Doc::CMFCApplication1Doc(const CMFCApplication1Doc& other)
    : CDocument()
    , m_pSample(nullptr)
    , m_p_levels(nullptr)
    , m_power(nullptr)
{
    CopyFrom(other);
}


CMFCApplication1Doc& CMFCApplication1Doc::operator=(const CMFCApplication1Doc& other)
{
    if (this != &other) {
        Free();
        CopyFrom(other);
    }
    return *this;
}


CMFCApplication1Doc::CMFCApplication1Doc(CMFCApplication1Doc&& other) noexcept
    : CDocument()
    , m_pSample(nullptr)
    , m_p_levels(nullptr)
    , m_power(nullptr)
{
    MoveFrom(std::move(other));
}


CMFCApplication1Doc& CMFCApplication1Doc::operator=(CMFCApplication1Doc&& other) noexcept
{
    if (this != &other) {
        Free();
        MoveFrom(std::move(other));
    }
    return *this;
}


BOOL CMFCApplication1Doc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;

    m_distribution.SetParams(0.5, 10);
    m_currentMethod = GenerationMethod::Bernoulli;

    delete m_pSample;

    switch (m_currentMethod) {
    case GenerationMethod::Bernoulli:
        m_pSample = new SampleBernulli(100, m_distribution, m_gen);
        break;
    case GenerationMethod::InverseFunction:
        m_pSample = new SampleTable(100, m_distribution, m_gen);
        break;
    }

    if (m_pSample) {
        m_pSample->Simulate();
        m_histogram.SetData(m_pSample, m_distribution);
        m_histogram.CalcChi();
    }

    return TRUE;
}

void CMFCApplication1Doc::OnModelDialog()
{
    CDialogBin dlg;

    dlg.m_P = m_distribution.GetP();
    dlg.m_Num_Exp = m_distribution.GetNumTries();
    dlg.m_Sample_Size = m_pSample ? m_pSample->GetSize() : 100;
    dlg.m_method = m_currentMethod;

    if (dlg.DoModal() == IDOK)
    {
        m_distribution.SetParams(dlg.m_P, dlg.m_Num_Exp);
        m_currentMethod = dlg.m_method;
        int sampleSize = dlg.m_Sample_Size;

        delete m_pSample;

        switch (m_currentMethod) {
        case GenerationMethod::Bernoulli:
            m_pSample = new SampleBernulli(sampleSize, m_distribution, m_gen);
            break;
        case GenerationMethod::InverseFunction:
            m_pSample = new SampleTable(sampleSize, m_distribution, m_gen);
            break;
        }

        if (m_pSample) {
            m_pSample->Simulate();
            m_histogram.SetData(m_pSample, m_distribution);
        }

        m_displayMode = DisplayMode::Binomial;
        UpdateAllViews(NULL);
    }

    
}

void CMFCApplication1Doc::OnRegenerateSample()
{
    if (m_pSample != nullptr)
    {
        m_pSample->Simulate();
        m_histogram.SetData(m_pSample, m_distribution);
        m_histogram.CalcChi();
        m_displayMode = DisplayMode::Binomial;
        UpdateAllViews(NULL);
    }
}

void CMFCApplication1Doc::OnXiSetParam()
{
    CXiParamDlg dlg;

    dlg.m_p0 = m_nullDistribution.GetP();
    dlg.m_k0 = m_nullDistribution.GetNumTries();
    dlg.m_p1 = m_distribution.GetP();
    dlg.m_k1 = m_distribution.GetNumTries();
    dlg.m_nBin = N_bin;
    dlg.m_nPVal = N_p_val;
    dlg.m_method = m_currentMethod;

    if (dlg.DoModal() == IDOK)
    {
        m_nullDistribution.SetParams(dlg.m_p0, dlg.m_k0);
        m_distribution.SetParams(dlg.m_p1, dlg.m_k1);
        N_bin = dlg.m_nBin;
        N_p_val = dlg.m_nPVal;
        m_currentMethod = dlg.m_method;

        delete m_pSample;

        switch (m_currentMethod) {
        case GenerationMethod::Bernoulli:
            m_pSample = new SampleBernulli(N_bin, m_distribution, m_gen);
            break;
        case GenerationMethod::InverseFunction:
            m_pSample = new SampleTable(N_bin, m_distribution, m_gen);
            break;
        }

        GenerateXiPValues();
        m_displayMode = DisplayMode::PValueECDF;
        UpdateAllViews(NULL);
    }
}


void CMFCApplication1Doc::OnXiRegenerateSample()
{
    GenerateXiPValues();
    m_displayMode = DisplayMode::PValueECDF;
    UpdateAllViews(NULL);
}

void CMFCApplication1Doc::GenerateXiPValues()
{
    if (m_p_levels) {
        delete[] m_p_levels;
    }

    if (m_pSample) {
        m_pSample->SetSize(N_bin);
    }

    m_p_levels = new double[N_p_val];

    for (int i = 0; i < N_p_val; ++i) {
        m_pSample->Simulate();
        m_histogram.SetData(m_pSample, m_nullDistribution);
        m_histogram.MergeBins();
        m_histogram.CalcChi();
        m_p_levels[i] = m_histogram.GetPLevel();
    }
    std::sort(m_p_levels, m_p_levels + N_p_val);
}

void CMFCApplication1Doc::OnPowerSet()
{
    CPowerParamDlg dlg;

    dlg.m_p0 = m_nullDistribution.GetP();
    dlg.m_k0 = m_nullDistribution.GetNumTries();
    dlg.m_p1 = m_distribution.GetP();
    dlg.m_k1 = m_distribution.GetNumTries();
    dlg.m_alpha = Alpha;
    dlg.m_nBin_min = BinN_min;
    dlg.m_nBin_max = BinN_max;
    dlg.m_nStep = BinN_step;
    dlg.m_method = m_currentMethod;
    dlg.m_N_p_val = N_p_val;

    if (dlg.DoModal() == IDOK)
    {
        m_nullDistribution.SetParams(dlg.m_p0, dlg.m_k0);
        m_distribution.SetParams(dlg.m_p1, dlg.m_k1);
        Alpha = dlg.m_alpha;
        BinN_min = dlg.m_nBin_min;
        BinN_max = dlg.m_nBin_max;
        BinN_step = dlg.m_nStep;
        m_currentMethod = dlg.m_method;
        N_p_val = dlg.m_N_p_val;

        delete m_pSample;
        switch (m_currentMethod) {
        case GenerationMethod::Bernoulli:
            m_pSample = new SampleBernulli(N_bin, m_distribution, m_gen);
            break;
        case GenerationMethod::InverseFunction:
            m_pSample = new SampleTable(N_bin, m_distribution, m_gen);
            break;
        }

        GeneratePowerFromN();
        m_displayMode = DisplayMode::PowerCurve;
        UpdateAllViews(NULL);
    }
}

void CMFCApplication1Doc::OnRegenPower()
{
    GeneratePowerFromN();
    m_displayMode = DisplayMode::PowerCurve;
    UpdateAllViews(NULL);
}

void CMFCApplication1Doc::GeneratePowerFromN()
{
    if (m_power) {
        delete[] m_power;
    }

    m_power = new double[GetPowerNPoints()];

    for (int i = 0; i < GetPowerNPoints(); ++i) {
        int reject_cnt = 0;
        m_pSample->SetSize(BinN_min + i*BinN_step);
        for (int j = 0; j < N_p_val; ++j) {
            m_pSample->Simulate();
            m_histogram.SetData(m_pSample, m_nullDistribution);
            m_histogram.MergeBins();
            m_histogram.CalcChi();
            if (Alpha > m_histogram.GetPLevel()) {
                ++reject_cnt;
            }
        }
        m_power[i] = (double)reject_cnt / (double)N_p_val;
    }
}




void CMFCApplication1Doc::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        // TODO: добавьте код сохранения
    }
    else
    {
        // TODO: добавьте код загрузки
    }
}

#ifdef SHARED_HANDLERS

// Поддержка для эскизов
void CMFCApplication1Doc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
    // Измените этот код для отображения данных документа
    dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

    CString strText = _T("TODO: implement thumbnail drawing here");
    LOGFONT lf;

    CFont* pDefaultGUIFont = CFont::FromHandle((HFONT)GetStockObject(DEFAULT_GUI_FONT));
    pDefaultGUIFont->GetLogFont(&lf);
    lf.lfHeight = 36;

    CFont fontDraw;
    fontDraw.CreateFontIndirect(&lf);

    CFont* pOldFont = dc.SelectObject(&fontDraw);
    dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
    dc.SelectObject(pOldFont);
}

// Поддержка обработчиков поиска
void CMFCApplication1Doc::InitializeSearchContent()
{
    CString strSearchContent;
    // Задание содержимого поиска из данных документа.
    // Части содержимого должны разделяться точкой с запятой ";"

    // Например:  strSearchContent = _T("точка;прямоугольник;круг;объект ole;");
    SetSearchContent(strSearchContent);
}

void CMFCApplication1Doc::SetSearchContent(const CString& value)
{
    if (value.IsEmpty())
    {
        RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
    }
    else
    {
        CMFCFilterChunkValueImpl* pChunk = nullptr;
        ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
        if (pChunk != nullptr)
        {
            pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
            SetChunkValue(pChunk);
        }
    }
}

#endif // SHARED_HANDLERS

// Диагностика CMFCApplication1Doc
#ifdef _DEBUG
void CMFCApplication1Doc::AssertValid() const
{
    CDocument::AssertValid();
}

void CMFCApplication1Doc::Dump(CDumpContext& dc) const
{
    CDocument::Dump(dc);
}
#endif //_DEBUG


