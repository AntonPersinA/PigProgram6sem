#include "pch.h"

#ifdef MFC_PROJECT

#include "Distribution.h"

#else

#include "../MFCApplication1/Distribution.h"

#endif


Distribution::Distribution()
    : m_p(0.5)
    , m_numTries(10)
    , m_maxCalculated(-1)
{
    m_probabilities = new double[m_numTries + 1]();
}

Distribution::Distribution(double p, int numTries)
    : m_p(p)
    , m_numTries(numTries)
    , m_maxCalculated(-1)
{
    m_probabilities = new double[m_numTries + 1]();
}

Distribution::~Distribution()
{
    delete[] m_probabilities;
}

void Distribution::Free()
{
    if (m_probabilities) delete[] m_probabilities;
    m_probabilities = nullptr;
    m_maxCalculated = -1;
}

void Distribution::CopyFrom(const Distribution& other)
{
    m_p = other.m_p;
    m_numTries = other.m_numTries;
    m_maxCalculated = other.m_maxCalculated;

    if (other.m_probabilities && m_numTries >= 0) {
        m_probabilities = new double[m_numTries + 1];
        for (int i = 0; i <= m_numTries; ++i) {
            m_probabilities[i] = other.m_probabilities[i];
        }
    }
    else {
        m_probabilities = nullptr;
    }
}

Distribution::Distribution(const Distribution& other)
    : m_p(0.5)
    , m_numTries(10)
    , m_probabilities(nullptr)
    , m_maxCalculated(-1)
{
    CopyFrom(other);
}

Distribution& Distribution::operator=(const Distribution& other)
{
    if (this != &other) {
        Free();
        CopyFrom(other);
    }
    return *this;
}

void Distribution::SetParams(double p, int numTries)
{
    m_p = p;
    m_numTries = numTries;
    m_maxCalculated = -1;
    if (m_probabilities) delete[] m_probabilities;
    m_probabilities = new double[m_numTries + 1]();
}


double Distribution::GetTheoreticalProb(int k)
{
    if (k < 0 || k > m_numTries) return 0.0;
    if (m_maxCalculated >= k) return m_probabilities[k];
    int start = m_maxCalculated + 1;

    if (start <= 0) { // Если ничего не вычислено
        m_probabilities[0] = pow(1.0 - m_p, m_numTries);
        start = 1;
        m_maxCalculated = 0;
    }

    // P(k+1) = P(k) * (n - k) / (k + 1) * p / q
    if (m_p != 1) {
        for (int i = start; i <= k; ++i) {
            m_probabilities[i] = m_probabilities[i - 1] * (double)(m_numTries - i + 1) * m_p / (i * (1.0 - m_p));
        }
    }
    else {
        for (int i = start; i <= k; ++i) {
            m_probabilities[i] = (i == m_numTries) ? 1.0 : 0.0;
        }
    }
    m_maxCalculated = (k > m_maxCalculated) ? k : m_maxCalculated;

    return m_probabilities[k];
}