#pragma once
#include <cmath>
#include <string>

class Distribution
{
public:
    Distribution();
    Distribution(double p, int numTries);
    ~Distribution();
    Distribution(const Distribution& other);
    Distribution& operator=(const Distribution& other);

    void SetParams(double p, int numTries);

    double GetP() const { return m_p; }
    int GetNumTries() const { return m_numTries; }

    // Теоретическая вероятность получить значение k
    double GetTheoreticalProb(int k);
    int GetNumStates() const { return m_numTries + 1; }
    std::string GetName() const { return "Binomial distribution"; }

    const double* GetProbabilities() const { return m_probabilities; }
private:
    void CopyFrom(const Distribution& other);
    void Free();

    double m_p{};
    int m_numTries{};
    double* m_probabilities{};
    int m_maxCalculated{};
};