#include "pch.h"
#include "Doc.h"
#include <algorithm>

ConsoleDoc::ConsoleDoc()
    : m_pSample(nullptr)
    , m_pLevels(nullptr)
    , m_power(nullptr)
    , m_currentMethod(GenerationMethod::Bernoulli)
    , m_n_bin(100)
    , m_n_p_val(10000)
    , m_maxDiff(0)
    , m_isUniform(false)
    , m_displayMode(DisplayMode::Binomial)
    , Alpha(0.05)
    , BinN_min(30)
    , BinN_max(200)
    , BinN_step(10)
{
    m_nullDist.SetParams(0.5, 10);
    m_altDist.SetParams(0.5, 10);
    m_pSample = new SampleBernulli(m_n_bin, m_altDist);
    m_pSample->Simulate();
    m_histogram.SetData(m_pSample, m_altDist);
    m_histogram.MergeBins();
    m_histogram.CalcChi();
}

ConsoleDoc::~ConsoleDoc() {
    delete m_pSample;
    delete[] m_pLevels;
    delete[] m_power;
}


ConsoleDoc::ConsoleDoc(const ConsoleDoc& other)
    : m_pSample(nullptr)
    , m_pLevels(nullptr)
    , m_power(nullptr)
{
    CopyFrom(other);
}


ConsoleDoc& ConsoleDoc::operator=(const ConsoleDoc& other)
{
    if (this != &other) {
        Free();
        CopyFrom(other);
    }
    return *this;
}


ConsoleDoc::ConsoleDoc(ConsoleDoc&& other) noexcept
    : m_pSample(nullptr)
    , m_pLevels(nullptr)
    , m_power(nullptr)
{
    MoveFrom(std::move(other));
}


ConsoleDoc& ConsoleDoc::operator=(ConsoleDoc&& other) noexcept
{
    if (this != &other) {
        Free();
        MoveFrom(std::move(other));
    }
    return *this;
}

void ConsoleDoc::Free()
{
    delete m_pSample;
    delete[] m_pLevels;
    delete[] m_power;
    m_pSample = nullptr;
    m_pLevels = nullptr;
    m_power = nullptr;
    m_n_bin = 100;
    m_n_p_val = 10000;
    m_currentMethod = GenerationMethod::Bernoulli;
    m_maxDiff = 0.0;
    m_isUniform = false;
    m_displayMode = DisplayMode::Binomial;
    Alpha = 0.05;
    BinN_min = 30;
    BinN_max = 200;
    BinN_step = 10;
}


void ConsoleDoc::CopyFrom(const ConsoleDoc& other)
{
    m_nullDist = other.m_nullDist;
    m_altDist = other.m_altDist;
    m_n_bin = other.m_n_bin;
    m_n_p_val = other.m_n_p_val;
    m_currentMethod = other.m_currentMethod;
    m_histogram = other.m_histogram;
    m_maxDiff = other.m_maxDiff;
    m_isUniform = other.m_isUniform;
    m_displayMode = other.m_displayMode;
    Alpha = other.Alpha;
    BinN_min = other.BinN_min;
    BinN_max = other.BinN_max;
    BinN_step = other.BinN_step;

    // Копируем m_pSample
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

    // Копируем m_pLevels
    if (other.m_pLevels && m_n_p_val > 0) {
        m_pLevels = new double[m_n_p_val];
        for (int i = 0; i < m_n_p_val; ++i) {
            m_pLevels[i] = other.m_pLevels[i];
        }
    }
    else {
        m_pLevels = nullptr;
    }

    // Копируем m_power
    if (other.m_power && GetPowerNPoints() > 0) {
        int points = other.GetPowerNPoints();
        m_power = new double[points];
        for (int i = 0; i < points; ++i) {
            m_power[i] = other.m_power[i];
        }
    }
    else {
        m_power = nullptr;
    }
}


void ConsoleDoc::MoveFrom(ConsoleDoc&& other) noexcept
{
    m_nullDist = std::move(other.m_nullDist);
    m_altDist = std::move(other.m_altDist);
    m_pSample = other.m_pSample;
    m_histogram = std::move(other.m_histogram);
    m_pLevels = other.m_pLevels;
    m_power = other.m_power;
    m_currentMethod = other.m_currentMethod;
    m_n_bin = other.m_n_bin;
    m_n_p_val = other.m_n_p_val;
    m_maxDiff = other.m_maxDiff;
    m_isUniform = other.m_isUniform;
    m_displayMode = other.m_displayMode;
    Alpha = other.Alpha;
    BinN_min = other.BinN_min;
    BinN_max = other.BinN_max;
    BinN_step = other.BinN_step;

    other.m_pSample = nullptr;
    other.m_pLevels = nullptr;
    other.m_power = nullptr;
}


void ConsoleDoc::SetModelParams(double p1, int k1, int n_bin, GenerationMethod method) {
    m_altDist.SetParams(p1, k1);
    m_currentMethod = method;
    m_n_bin = n_bin;
    delete m_pSample;

    switch (m_currentMethod) {
    case GenerationMethod::Bernoulli:
        m_pSample = new SampleBernulli(m_n_bin, m_altDist);
        break;
    case GenerationMethod::InverseFunction:
        m_pSample = new SampleTable(m_n_bin, m_altDist);
        break;
    }

    m_pSample->Simulate();
    m_histogram.SetData(m_pSample, m_altDist);
    m_displayMode = DisplayMode::Binomial;
}

void ConsoleDoc::RegenerateSample() {
    if (m_pSample) {
        m_pSample->Simulate();
        m_histogram.SetData(m_pSample, m_altDist);
    }
}

void ConsoleDoc::SetHypothesisParams(double p0, int k0, double p1, int k1, int n_bin, int n_p_val, GenerationMethod method) {
    m_nullDist.SetParams(p0, k0);
    m_altDist.SetParams(p1, k1);
    m_n_bin = n_bin;
    m_n_p_val = n_p_val;
    m_currentMethod = method;

    switch (m_currentMethod) {
    case GenerationMethod::Bernoulli:
        m_pSample = new SampleBernulli(m_n_bin, m_altDist);
        break;
    case GenerationMethod::InverseFunction:
        m_pSample = new SampleTable(m_n_bin, m_altDist);
        break;
    }
}

void ConsoleDoc::GeneratePValues() {
    delete[] m_pLevels;
    m_pLevels = new double[m_n_p_val];

    delete m_pSample;
    switch (m_currentMethod) {
    case GenerationMethod::Bernoulli:
        m_pSample = new SampleBernulli(m_n_bin, m_altDist);
        break;
    case GenerationMethod::InverseFunction:
        m_pSample = new SampleTable(m_n_bin, m_altDist);
        break;
    }

    for (int i = 0; i < m_n_p_val; ++i) {
        m_pSample->Simulate();
        m_histogram.SetData(m_pSample, m_nullDist);
        m_histogram.MergeBins();
        m_histogram.CalcChi();
        m_pLevels[i] = m_histogram.GetPLevel();
    }
    std::sort(m_pLevels, m_pLevels + m_n_p_val);

    // Расчет KS
    m_maxDiff = 0;
    for (int i = 0; i < m_n_p_val; ++i) {
        double ecdf_left = (double)i / m_n_p_val;           // слева от точки
        double ecdf_right = (double)(i + 1) / m_n_p_val;    // справа от точки
        double diff1 = fabs(ecdf_right - m_pLevels[i]);     // |(i+1)/n - x_i|
        double diff2 = fabs(m_pLevels[i] - ecdf_left);      // |x_i - i/n|
        double diff = (diff1 > diff2) ? diff1 : diff2;
        if (diff > m_maxDiff) m_maxDiff = diff;
    }
    m_isUniform = (m_maxDiff < 1.358 / sqrt(m_n_p_val));
    m_displayMode = DisplayMode::PValueECDF;
}



void ConsoleDoc::SetPowerParams(double p0, int k0, double p1, int k1,
    int n_min, int n_max, int n_step, double alpha, GenerationMethod method)
{
    m_nullDist.SetParams(p0, k0);
    m_altDist.SetParams(p1, k1);
    BinN_min = n_min;
    BinN_max = n_max;
    BinN_step = n_step;
    Alpha = alpha;
    m_currentMethod = method;

    switch (m_currentMethod) {
    case GenerationMethod::Bernoulli:
        m_pSample = new SampleBernulli(m_n_bin, m_altDist);
        break;
    case GenerationMethod::InverseFunction:
        m_pSample = new SampleTable(m_n_bin, m_altDist);
        break;
    }
}

void ConsoleDoc::GeneratePowerFromN()
{
    if (m_power) {
        delete[] m_power;
    }

    m_power = new double[GetPowerNPoints()];

    const int PowerPrecision = 200;
    for (int i = 0; i < GetPowerNPoints(); ++i) {
        int reject_cnt = 0;
        m_pSample->SetSize(BinN_min + i * BinN_step);
        for (int j = 0; j < PowerPrecision; ++j) {
            m_pSample->Simulate();
            m_histogram.SetData(m_pSample, m_nullDist);
            m_histogram.MergeBins();
            m_histogram.CalcChi();
            if (Alpha > m_histogram.GetPLevel()) {
                ++reject_cnt;
            }
        }
        m_power[i] = (double)reject_cnt / (double)PowerPrecision;
    }
}
