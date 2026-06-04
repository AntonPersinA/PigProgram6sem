#pragma once

#ifdef MFC_PROJECT

#include "Sample.h"

#else

#include "../MFCApplication1/Sample.h"

#endif

class SampleTable : public Sample
{
public:
    SampleTable(std::mt19937& gen);
    SampleTable(int size, const Distribution& dist, std::mt19937& gen);
    virtual ~SampleTable();

    SampleTable(const SampleTable& other);
    SampleTable& operator=(const SampleTable& other);
    SampleTable(SampleTable&& other) noexcept;
    SampleTable& operator=(SampleTable&& other) noexcept;

    virtual void Simulate() override;
};