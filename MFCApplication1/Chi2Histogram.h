#pragma once
#ifdef MFC_PROJECT

#include "Sample.h"
#include "Distribution.h"

#else

#include "../MFCApplication1/Sample.h"
#include "../MFCApplication1/Distribution.h"

#endif


class Chi2Histogram
{
public:
    Chi2Histogram();
    ~Chi2Histogram();
    Chi2Histogram(const Chi2Histogram& other);
    Chi2Histogram& operator=(const Chi2Histogram& other);
    Chi2Histogram(Chi2Histogram&& other) noexcept;
    Chi2Histogram& operator=(Chi2Histogram&& other) noexcept;

    void SetData(const Sample* pSample, Distribution& theoreticalDist);

    void CalcChi();

    const int* GetEmpiricalFreq() const { return m_empiricalFreq; }
    const double* GetTheoreticalFreq() const { return m_theoreticalFreq; }
    
    int GetNumBins() const { return m_numBins; }
    double GetChiStat() const { return m_chiStat; }
    int GetDegreesOfFreedom() const { return m_df; }
    double GetPLevel() const { return m_pLevel; }
    int GetSampleSize() const { return m_sampleSize; }
    void MergeBins();

private:
    // void BuildHistogram();
    void CopyFrom(const Chi2Histogram& other);
    void MoveFrom(Chi2Histogram&& other) noexcept;
    void Free();

    int* m_empiricalFreq{};
    double* m_theoreticalFreq{};
    int m_numBins{};
    int m_sampleSize{};

    double m_chiStat{};
    int m_df{}; // число степеней свободы
    double m_pLevel{};
};