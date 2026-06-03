#pragma once
#include "../MFCApplication1/Distribution.h"
#include "../MFCApplication1/SampleBernulli.h"
#include "../MFCApplication1/SampleTable.h"
#include "../MFCApplication1/Chi2Histogram.h"
#include "../MFCApplication1/Enums.h"

class ConsoleDoc {
public:
    ConsoleDoc();
    ~ConsoleDoc();

    ConsoleDoc(const ConsoleDoc& other);
    ConsoleDoc& operator=(const ConsoleDoc& other);
    ConsoleDoc(ConsoleDoc&& other) noexcept;
    ConsoleDoc& operator=(ConsoleDoc&& other) noexcept;

    void SetModelParams(double p1, int k1, int n_bin, GenerationMethod method);
    void RegenerateSample();

    void SetHypothesisParams(double p0, int k0, double p1, int k1, int n_bin, int n_p_val, GenerationMethod method);
    void GeneratePValues();


    void SetPowerParams(double p0, int k0, double p1, int k1,
        int n_min, int n_max, int n_step, double alpha, GenerationMethod method);
    void GeneratePowerFromN();

    // Геттеры для View
    double GetP1() const { return m_altDist.GetP(); }
    int GetK1() const { return m_altDist.GetNumTries(); }
    int GetNBin() const { return m_n_bin; }
    GenerationMethod GetMethod() const { return m_currentMethod; }

    double GetP0() const { return m_nullDist.GetP(); }
    int GetK0() const { return m_nullDist.GetNumTries(); }
    int GetNPVals() const { return m_n_p_val; }

    const int* GetEmpFreq() const { return m_histogram.GetEmpiricalFreq(); }
    int GetNumBins() const { return m_histogram.GetNumBins(); }
    double GetTheoreticalProb(int k) { return m_altDist.GetTheoreticalProb(k); }

    const double* GetPLevels() const { return m_pLevels; }
    double GetMaxDiff() const { return m_maxDiff; }
    bool IsUniform() const { return m_isUniform; }

    const double* GetPower() const { return m_power; }
    double GetAlpha() const { return Alpha; }
    int GetN_min() const { return BinN_min; }
    int GetN_max() const { return BinN_max; }
    int GetN_step() const { return BinN_step; }
    int GetPowerNPoints() const // это размер массива m_power
    {
        return ((BinN_max - BinN_min) / BinN_step) + 1;
    }
private:
    void CopyFrom(const ConsoleDoc& other);
    void MoveFrom(ConsoleDoc&& other) noexcept;
    void Free();

    Distribution m_nullDist; // распределение H0: Bin(p0, k0)
    Distribution m_altDist; // распределение H1: Bin(p1, k1)
    Sample* m_pSample;
    Chi2Histogram m_histogram;
    double* m_pLevels;
    double* m_power;  // массив power

    int m_n_bin; // размер выборки для Bin (p, k)
    int m_n_p_val; // размер массива p-value
    double m_maxDiff;
    bool m_isUniform;

    double Alpha; // уровень значимости
    int BinN_min, BinN_max, BinN_step;

    GenerationMethod m_currentMethod;
    DisplayMode m_displayMode;
};