#include "pch.h"


#ifdef MFC_PROJECT

#include "SampleBernulli.h"

#else

#include "../MFCApplication1/SampleBernulli.h"

#endif

SampleBernulli::SampleBernulli(std::mt19937& gen)
    : Sample(gen)
{
}

SampleBernulli::SampleBernulli(int size, const Distribution& dist, std::mt19937& gen)
    : Sample(gen)
{
    m_size = size;
    m_distribution = dist;
    AllocateData();
}

SampleBernulli::~SampleBernulli()
{
}

SampleBernulli::SampleBernulli(const SampleBernulli& other)
    : Sample(other)
{
}


SampleBernulli& SampleBernulli::operator=(const SampleBernulli& other)
{
    if (this != &other) {
        Sample::operator=(other);
    }
    return *this;
}


SampleBernulli::SampleBernulli(SampleBernulli&& other) noexcept
    : Sample(std::move(other))
{
}


SampleBernulli& SampleBernulli::operator=(SampleBernulli&& other) noexcept
{
    if (this != &other) {
        Sample::operator=(std::move(other));
    }
    return *this;
}
void SampleBernulli::Simulate()
{
    if (m_pData == nullptr) {
        AllocateData();
    }

    std::uniform_real_distribution<double> dist_real(0.0, 1.0);
    double p = m_distribution.GetP();
    int numTries = m_distribution.GetNumTries();
    std::mt19937& gen = GetGenerator();

    for (int i = 0; i < m_size; ++i) {
        int k = 0;
        for (int j = 0; j < numTries; ++j) {
            if (dist_real(gen) < p) {
                ++k;
            }
        }
        m_pData[i] = k;
    }
}