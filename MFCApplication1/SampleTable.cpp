#include "pch.h"

#ifdef MFC_PROJECT

#include "SampleTable.h"

#else

#include "../MFCApplication1/SampleTable.h"

#endif

#include <chrono>

SampleTable::SampleTable(std::mt19937& gen)
    : Sample(gen)
{
}

SampleTable::SampleTable(int size, const Distribution& dist, std::mt19937& gen)
    : Sample(gen)
{
    m_size = size;
    m_distribution = dist;
    AllocateData();
}

SampleTable::~SampleTable()
{
}


SampleTable::SampleTable(const SampleTable& other)
    : Sample(other)
{
}


SampleTable& SampleTable::operator=(const SampleTable& other)
{
    if (this != &other) {
        Sample::operator=(other);
    }
    return *this;
}


SampleTable::SampleTable(SampleTable&& other) noexcept
    : Sample(std::move(other))
{
}


SampleTable& SampleTable::operator=(SampleTable&& other) noexcept
{
    if (this != &other) {
        Sample::operator=(std::move(other));
    }
    return *this;
}


void SampleTable::Simulate()
{
    if (m_pData == nullptr) {
        AllocateData();
    }

    double p = m_distribution.GetP();
    int numTries = m_distribution.GetNumTries();
    std::mt19937& gen = GetGenerator();

    double q = p;
    if (p > 0.5) {
        q = 1.0 - p;
    }
    double l = q / (1.0 - q);

    std::uniform_real_distribution<double> dist_real(0.0, 1.0);

    for (int i = 0; i < m_size; ++i) {
        double alpha = dist_real(gen);
        double s = pow(1.0 - q, numTries);
        double t = s;
        int k = 0;

        for (s = t; s < alpha; s += t) {
            t *= (numTries - k) * l / (k + 1);
            ++k;
        }

        if (p > 0.5) {
            m_pData[i] = numTries - k;
        }
        else {
            m_pData[i] = k;
        }
    }
}