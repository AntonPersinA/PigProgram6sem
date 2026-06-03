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
    Sample() : m_size(0), m_pData(nullptr) {}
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

    static std::mt19937& GetGenerator()
    {
        static std::mt19937 gen(static_cast<unsigned int>(
            std::chrono::steady_clock::now().time_since_epoch().count()));
        return gen;
    }

protected:
    int* m_pData;
    int m_size;
    Distribution m_distribution;
};