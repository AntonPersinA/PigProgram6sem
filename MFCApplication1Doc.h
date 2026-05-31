#pragma once
#include "Distribution.h"
#include "Sample.h"
#include "Chi2Histogram.h"
#include "SampleBernulli.h"
#include "SampleTable.h"
#include "CXiParamDlg.h"
#include "CPowerParamDlg.h"
#include "Enums.h"

class CMFCApplication1Doc : public CDocument
{
protected:
    CMFCApplication1Doc() noexcept;
    DECLARE_DYNCREATE(CMFCApplication1Doc)

public:
    virtual ~CMFCApplication1Doc();
    CMFCApplication1Doc(const CMFCApplication1Doc& other);
    CMFCApplication1Doc& operator=(const CMFCApplication1Doc& other);
    CMFCApplication1Doc(CMFCApplication1Doc&& other) noexcept;
    CMFCApplication1Doc& operator=(CMFCApplication1Doc&& other) noexcept;

#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif
public:
    virtual BOOL OnNewDocument() override;
    virtual void Serialize(CArchive& ar);
    
    GenerationMethod GetCurrentMethod() const { return m_currentMethod; }
    DisplayMode GetDisplayMode() const { return m_displayMode; }
    void SetDisplayMode(DisplayMode mode) { m_displayMode = mode; UpdateAllViews(NULL); }
    
    int GetN_bin() const { return N_bin; }
    int GetN_p_vald() const { return N_p_val; }

    // Доступ к данным
    Distribution* GetDistribution() { return &m_distribution; }
    Sample* GetSample() { return m_pSample; }
    const Chi2Histogram* GetHistogram() { return &m_histogram; }

    const double* GetPLevels() const { return m_p_levels; }
    const double* GetPower() const { return m_power; }
    int GetPLevelsSize() const { return N_p_val; }
    double GetAlpha() const { return Alpha; }
    int GetN_min() const { return BinN_min; }
    int GetN_max() const { return BinN_max; }
    int GetN_step() const { return BinN_step; }
    int GetPowerNPoints() const // это размер массива m_power
    { 
        return ((BinN_max - BinN_min) / BinN_step) + 1; 
    }


    void GenerateXiPValues();
    void GeneratePowerFromN();




    Distribution* GetNullDistribution() { return &m_nullDistribution; }
    Distribution* GetAltDistribution() { return &m_distribution; }
    int GetNBin() const { return N_bin; }
    int GetNPVal() const { return N_p_val; }

    const double* GetXiPLevels() const { return m_p_levels; }

    void SetModelParams(double p1, int k1, int n_bin, GenerationMethod method);
    void RegenerateSample();
    void SetHypothesisParams(double p0, int k0, double p1, int k1, int n_bin, int n_p_val, GenerationMethod method);
    void GeneratePValues();
    void SetPowerParams(double p0, int k0, double p1, int k1,
        int n_min, int n_max, int n_step, double alpha, GenerationMethod method);


#ifdef SHARED_HANDLERS
    virtual void InitializeSearchContent();
    virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif

private:
    void CopyFrom(const CMFCApplication1Doc& other);
    void MoveFrom(CMFCApplication1Doc&& other) noexcept;
    void Free();

    Distribution m_nullDistribution; // распределения H_0
    Distribution m_distribution; // распределения H_1
    Sample* m_pSample;
    Chi2Histogram m_histogram;


    double* m_p_levels;  // массив p-values
    double* m_power;  // массив power
    int N_bin = 100; // Bin(p_0, k_0) sample size
    int N_p_val = 10000; // p-value sample array size

    double Alpha; // уровень значимости
    int BinN_min, BinN_max, BinN_step;

    GenerationMethod m_currentMethod; // текущий метод генерации (0 или 1)
    DisplayMode m_displayMode = IntToDisplayMode(0); // 0 - Binomial, 1 - Xi_sq p-value histogram

public:
    DECLARE_MESSAGE_MAP()
    afx_msg void OnRegenerateSample();
    afx_msg void OnModelDialog();

    afx_msg void OnXiRegenerateSample();
    afx_msg void OnXiSetParam();

    afx_msg void OnPowerSet();
    afx_msg void OnRegenPower();
};