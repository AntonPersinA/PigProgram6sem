
#include "pch.h"

#ifdef MFC_PROJECT

#include "Chi2Histogram.h"
#include "probdist.h"

#else

#include "../MFCApplication1/Chi2Histogram.h"
#include "../MFCApplication1/probdist.h"

#endif


Chi2Histogram::Chi2Histogram()
    : m_empiricalFreq(nullptr)
    , m_theoreticalFreq(nullptr)
    , m_numBins(0)
    , m_sampleSize(0)
    , m_chiStat(0.0)
    , m_df(0)
    , m_pLevel(0.0)
{
}

Chi2Histogram::~Chi2Histogram()
{
    delete[] m_empiricalFreq;
    delete[] m_theoreticalFreq;
}

Chi2Histogram::Chi2Histogram(const Chi2Histogram& other)
    : m_empiricalFreq(nullptr)
    , m_theoreticalFreq(nullptr)
    , m_numBins(0)
    , m_sampleSize(0)
    , m_chiStat(0.0)
    , m_df(0)
    , m_pLevel(0.0)
{
    CopyFrom(other);
}

Chi2Histogram& Chi2Histogram::operator=(const Chi2Histogram& other)
{
    if (this != &other) {
        Free();
        CopyFrom(other);
    }
    return *this;
}


Chi2Histogram::Chi2Histogram(Chi2Histogram&& other) noexcept
    : m_empiricalFreq(nullptr)
    , m_theoreticalFreq(nullptr)
    , m_numBins(0)
    , m_sampleSize(0)
    , m_chiStat(0.0)
    , m_df(0)
    , m_pLevel(0.0)
{
    MoveFrom(std::move(other));
}


Chi2Histogram& Chi2Histogram::operator=(Chi2Histogram&& other) noexcept
{
    if (this != &other) {
        Free();
        MoveFrom(std::move(other));
    }
    return *this;
}


void Chi2Histogram::Free()
{
    delete[] m_empiricalFreq;
    delete[] m_theoreticalFreq;
    m_empiricalFreq = nullptr;
    m_theoreticalFreq = nullptr;
    m_numBins = 0;
    m_sampleSize = 0;
    m_chiStat = 0.0;
    m_df = 0;
    m_pLevel = 0.0;
}

void Chi2Histogram::CopyFrom(const Chi2Histogram& other)
{
    m_numBins = other.m_numBins;
    m_sampleSize = other.m_sampleSize;
    m_chiStat = other.m_chiStat;
    m_df = other.m_df;
    m_pLevel = other.m_pLevel;

    if (other.m_empiricalFreq && other.m_numBins > 0) {
        m_empiricalFreq = new int[other.m_numBins];
        for (int i = 0; i < other.m_numBins; ++i) {
            m_empiricalFreq[i] = other.m_empiricalFreq[i];
        }
    }
    else {
        m_empiricalFreq = nullptr;
    }

    if (other.m_theoreticalFreq && other.m_numBins > 0) {
        m_theoreticalFreq = new double[other.m_numBins];
        for (int i = 0; i < other.m_numBins; ++i) {
            m_theoreticalFreq[i] = other.m_theoreticalFreq[i];
        }
    }
    else {
        m_theoreticalFreq = nullptr;
    }
}

void Chi2Histogram::MoveFrom(Chi2Histogram&& other) noexcept
{
    m_empiricalFreq = other.m_empiricalFreq;
    m_theoreticalFreq = other.m_theoreticalFreq;
    m_numBins = other.m_numBins;
    m_sampleSize = other.m_sampleSize;
    m_chiStat = other.m_chiStat;
    m_df = other.m_df;
    m_pLevel = other.m_pLevel;

    other.m_empiricalFreq = nullptr;
    other.m_theoreticalFreq = nullptr;
    other.m_numBins = 0;
    other.m_sampleSize = 0;
    other.m_chiStat = 0.0;
    other.m_df = 0;
    other.m_pLevel = 0.0;
}

void Chi2Histogram::SetData(const Sample* pSample, Distribution& theoreticalDist)
{
    if (pSample == nullptr || pSample->GetSize() == 0) return;

    // Инициализируем массивы частот
    int maxPossibleValue = theoreticalDist.GetNumTries();
    if (m_empiricalFreq) delete[] m_empiricalFreq;
    if (m_theoreticalFreq) delete[] m_theoreticalFreq;
    m_empiricalFreq = new int[maxPossibleValue + 1]();
    m_theoreticalFreq = new double[maxPossibleValue + 1]();

    m_sampleSize = pSample->GetSize();
    const int* pData = pSample->GetData();
    // эмпирические частоты
    for (int i = 0; i < m_sampleSize; ++i) {
        if (pData[i] >= 0 && pData[i] <= maxPossibleValue) {
            ++m_empiricalFreq[pData[i]];
        }
    }

    // теоретические частоты
    for (int k = 0; k <= maxPossibleValue; ++k) {
        double prob = theoreticalDist.GetTheoreticalProb(k);
        m_theoreticalFreq[k] = prob * m_sampleSize;
    }

    m_numBins = maxPossibleValue + 1;
}

void Chi2Histogram::MergeBins()
{
    // Объединяем столбцы с теоретической частотой < 5
    const double MIN_FREQ = 5.0;

    int* newEmpFreq = new int[m_numBins]();
    double* newTheorFreq = new double[m_numBins]();
    int newCount = 0;

    double sumEmp = 0, sumTheor = 0;

    for (int i = 0; i < m_numBins; ++i) {
        sumEmp += m_empiricalFreq[i];
        sumTheor += m_theoreticalFreq[i];

        if (sumTheor >= MIN_FREQ) {
            newEmpFreq[newCount] = (int)sumEmp;
            newTheorFreq[newCount] = sumTheor;
            ++newCount;
            sumEmp = 0;
            sumTheor = 0;
        } else if (i == m_numBins - 1 && newCount != 1) {
            newEmpFreq[newCount] = (int)sumEmp;
            newTheorFreq[newCount] = sumTheor;
        } else if (i == m_numBins - 1) {
            newEmpFreq[newCount] = (int)sumEmp;
            newTheorFreq[newCount] = sumTheor;
            ++newCount;
        }
    }

    // Заменяем старые массивы новыми
    delete[] m_empiricalFreq;
    delete[] m_theoreticalFreq;

    m_empiricalFreq = new int[newCount];
    m_theoreticalFreq = new double[newCount];
    m_numBins = newCount;

    for (int i = 0; i < newCount; ++i) {
        m_empiricalFreq[i] = newEmpFreq[i];
        m_theoreticalFreq[i] = newTheorFreq[i];
    }
    delete[] newEmpFreq;
    delete[] newTheorFreq;
}

void Chi2Histogram::CalcChi()
{
    m_chiStat = 0.0;
    for (int i = 0; i < m_numBins; ++i) {
        double diff = m_empiricalFreq[i] - m_theoreticalFreq[i];
        m_chiStat += (diff * diff) / m_theoreticalFreq[i];
    }

    m_df = m_numBins - 1;
    if (m_df < 1) m_df = 1;

    m_pLevel = 1.0 - pChi(m_chiStat, m_df);
}