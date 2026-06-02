#pragma once
#include "Sample.h"

class SampleBernulli : public Sample
{
public:
    SampleBernulli();
    SampleBernulli(int size, const Distribution& dist);
    virtual ~SampleBernulli();

    SampleBernulli(const SampleBernulli& other);
    SampleBernulli& operator=(const SampleBernulli& other);
    SampleBernulli(SampleBernulli&& other) noexcept;
    SampleBernulli& operator=(SampleBernulli&& other) noexcept;

    virtual void Simulate() override;

};