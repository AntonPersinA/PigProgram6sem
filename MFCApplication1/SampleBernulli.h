#pragma once

#ifdef MFC_PROJECT

#include "Sample.h"

#else

#include "../MFCApplication1/Sample.h"

#endif

class SampleBernulli : public Sample
{
public:
    SampleBernulli(std::mt19937& gen);
    SampleBernulli(int size, const Distribution& dist, std::mt19937& gen);
    virtual ~SampleBernulli();

    SampleBernulli(const SampleBernulli& other);
    SampleBernulli& operator=(const SampleBernulli& other);
    SampleBernulli(SampleBernulli&& other) noexcept;
    SampleBernulli& operator=(SampleBernulli&& other) noexcept;

    virtual void Simulate() override;

};