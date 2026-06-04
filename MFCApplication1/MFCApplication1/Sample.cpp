#include "pch.h"

#ifdef MFC_PROJECT

#include "Sample.h"

#else

#include "../MFCApplication1/Sample.h"

#endif

Sample::Sample(std::mt19937& gen)
    : m_gen(gen)
    , m_size(0)
    , m_pData(nullptr)
{
}

Sample::Sample(const Sample& other)
    : m_gen(other.m_gen)
    , m_size(other.m_size)
    , m_distribution(other.m_distribution)
{
    if (m_size > 0) {
        m_pData = new int[m_size];
        for (int i = 0; i < m_size; ++i) {
            m_pData[i] = other.m_pData[i];
        }
    }
    else {
        m_pData = nullptr;
    }
}

Sample& Sample::operator=(const Sample& other)
{
    if (this != &other) {
        delete[] m_pData;
        m_size = other.m_size;
        m_distribution = other.m_distribution;
        m_gen = other.m_gen;
        if (m_size > 0) {
            m_pData = new int[m_size];
            for (int i = 0; i < m_size; ++i) {
                m_pData[i] = other.m_pData[i];
            }
        }
        else {
            m_pData = nullptr;
        }
    }
    return *this;
}

Sample::Sample(Sample&& other) noexcept
    : m_pData(other.m_pData)
    , m_size(other.m_size)
    , m_distribution(std::move(other.m_distribution))
    , m_gen(other.m_gen)
{
    other.m_pData = nullptr;
    other.m_size = 0;
}

Sample& Sample::operator=(Sample&& other) noexcept
{
    if (this != &other) {
        delete[] m_pData;
        m_pData = other.m_pData;
        m_size = other.m_size;
        m_distribution = std::move(other.m_distribution);
        m_gen = other.m_gen;

        other.m_pData = nullptr;
        other.m_size = 0;
    }
    return *this;
}

void Sample::SetSize(int size)
{
    if (m_size != size) {
        delete[] m_pData;
        m_size = size;
        m_pData = (size > 0) ? new int[size] : nullptr;
    }
}
void Sample::AllocateData()
{
    if (m_pData) delete[] m_pData;
    m_pData = new int[m_size];
}