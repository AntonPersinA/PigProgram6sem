#pragma once
#ifdef MFC_PROJECT

#include "Distribution.h"

#else

#include "../MFCApplication1/Distribution.h"

#endif

#include <random>
#include <chrono>


class Sample
{
public:
    Sample(std::mt19937& gen);
    virtual ~Sample() { delete[] m_pData; }
    Sample(const Sample& other);
    Sample& operator=(const Sample& other);
    Sample(Sample&& other) noexcept;
    Sample& operator=(Sample&& other) noexcept;

    virtual void Simulate() = 0;

    virtual void SetDistribution(const Distribution& dist) { m_distribution = dist; }

    const int* GetData() const { return m_pData; }
    int GetSize() const { return m_size; }

    void SetSize(int size);
    void AllocateData();

    std::mt19937& GetGenerator() { return m_gen; }

protected:
    std::mt19937& m_gen;
    int* m_pData{};
    int m_size{};
    Distribution m_distribution{};
};