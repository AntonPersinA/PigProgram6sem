#pragma once
#include "Sample.h"

class SampleTable : public Sample
{
public:
    SampleTable();
    SampleTable(int size, const Distribution& dist);
    virtual ~SampleTable();

    SampleTable(const SampleTable& other);
    SampleTable& operator=(const SampleTable& other);
    SampleTable(SampleTable&& other) noexcept;
    SampleTable& operator=(SampleTable&& other) noexcept;

    virtual void Simulate() override;
};