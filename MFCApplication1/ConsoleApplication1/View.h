#pragma once
#include "Doc.h"
#include "../MFCApplication1/Enums.h"

class ConsoleView {
public:
    void Run();

private:
    void PrintMethod(GenerationMethod method) const;
private:
    ConsoleDoc m_doc;

    void PrintMenu() const;
    void PrintInfo() const;
    void SetModel();
    void SetHypothesis();
    void SetPowerParams();
    void ShowHistogram();
    void ShowECDF() const;
    void ShowPowerCurve() const;
};