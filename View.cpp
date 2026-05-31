#include "pch.h"
#include "View.h"
#include <iostream>

void ConsoleView::Run() {
    int choice;
    do {
        PrintMenu();
        scanf_s("%d", &choice);
        switch (choice) {
        case 1: SetModel(); break;
        case 2: m_doc.RegenerateSample(); ShowHistogram(); break;
        case 3: SetHypothesis(); break;
        case 4: m_doc.GeneratePValues(); ShowECDF(); break;
        case 5: SetPowerParams(); break;
        case 6: m_doc.GeneratePowerFromN(); ShowPowerCurve(); break;
        case 7: PrintInfo(); break;
        }
    } while (choice != 0);
}

void ConsoleView::PrintMethod(GenerationMethod method) const {
    switch (method) {
    case GenerationMethod::Bernoulli:
        printf("Bernoulli");
        break;
    case GenerationMethod::InverseFunction:
        printf("Inverse function");
        break;
    }
}

void ConsoleView::PrintMenu() const {
    printf("\n0.Exit 1.Set model 2.Regenerate Bin\n");
    printf("3.Set H0/H1 4.Regenerate p-values\n");
    printf("5.Set Power params 6.Regenerate Power 7.Information\n");
}

void ConsoleView::PrintInfo() const {
    printf("\n=== PARAMETERS DESCRIPTION ===\n");
    printf("p0, k0 - parameters of null hypothesis H0: Bin(p0, k0)\n");
    printf("p1, k1 - parameters of alternative hypothesis H1: Bin(p1, k1)\n");
    printf("n_bin   - sample size for Binomial distribution\n");
    printf("n_p_val - number of p-values generated for ECDF\n");
    printf("method  - generation method: 0 = Bernoulli, 1 = Inverse function\n");
    printf("==============================\n");
}

void ConsoleView::SetModel() {
    double p1; int k1, n_bin, methodInt;
    printf("p1 k1 n_bin method: ");
    scanf_s("%lf %d %d %d", &p1, &k1, &n_bin, &methodInt);
    GenerationMethod method = IntToMethod(methodInt);
    m_doc.SetModelParams(p1, k1, n_bin, method);
    ShowHistogram();
}

void ConsoleView::SetHypothesis() {
    double p0, p1; int k0, k1, n_bin, n_p_val, methodInt;
    printf("p0 k0 p1 k1 n_bin n_p_val method (0/1): ");
    scanf_s("%lf %d %lf %d %d %d %d", &p0, &k0, &p1, &k1, &n_bin, &n_p_val, &methodInt);

    GenerationMethod method = IntToMethod(methodInt);
    m_doc.SetHypothesisParams(p0, k0, p1, k1, n_bin, n_p_val, method);
    m_doc.GeneratePValues();
    ShowECDF();
}

void ConsoleView::SetPowerParams()
{
    double p0, p1, alpha;
    int k0, k1, n_min, n_max, n_step, methodInt;

    printf("p0 k0 p1 k1 n_min n_max n_step alpha method (0/1): ");
    scanf_s("%lf %d %lf %d %d %d %d %lf %d",
        &p0, &k0, &p1, &k1, &n_min, &n_max, &n_step, &alpha, &methodInt);

    GenerationMethod method = IntToMethod(methodInt);
    m_doc.SetPowerParams(p0, k0, p1, k1, n_min, n_max, n_step, alpha, method);
    m_doc.GeneratePowerFromN();
    ShowPowerCurve();
}

void ConsoleView::ShowHistogram() {
    printf("\np1=%.2f k1=%d n_bin=%d method=",
        m_doc.GetP1(), m_doc.GetK1(), m_doc.GetNBin());
    PrintMethod(m_doc.GetMethod());
    printf("\n");

    int min_emp = m_doc.GetNumBins();
    int max_emp = 0;
    for (int i = 0; i <= m_doc.GetNumBins(); ++i) {
        if (m_doc.GetEmpFreq()[i] > 0) max_emp = i;
        if (m_doc.GetEmpFreq()[i] > 0 && min_emp == m_doc.GetNumBins()) 
            min_emp = i;
    }
    for (int i = min_emp; i <= max_emp; ++i) {
        double empDensity = (double)m_doc.GetEmpFreq()[i] / m_doc.GetNBin();
        double theorProb = m_doc.GetTheoreticalProb(i);
        double diff = fabs(empDensity - theorProb);
        printf("%d|%.5f|%.5f|%.3e\n", i, empDensity, theorProb, diff);
    }
}

void ConsoleView::ShowECDF() const {
    printf("\np0=%.2f k0=%d p1=%.2f k1=%d n_bin=%d n_p_val=%d method=",
        m_doc.GetP0(), m_doc.GetK0(), m_doc.GetP1(), m_doc.GetK1(),
        m_doc.GetNBin(), m_doc.GetNPVals());
    PrintMethod(m_doc.GetMethod());
    printf("\n");

    int n = m_doc.GetNPVals();

    for (int i = 0; i <= 20; ++i) {
        double x = i * 0.05;
        double ecdf = 0;
        for (int k = 0; k < n; ++k)
            if (m_doc.GetPLevels()[k] <= x) ecdf++;
        ecdf /= n;
        double diff = fabs(ecdf - x);
        printf("%.5f|%.5f|%.5f|%.3e\n", x, x, ecdf, diff);
    }

    printf("KS=%.4f %s\n", m_doc.GetMaxDiff(),
        m_doc.IsUniform() ? "Uniform" : "Non-Uniform");
}


void ConsoleView::ShowPowerCurve() const
{
    printf("\n=== Power Curve ===\n");
    printf("H_0: Bin(%.2f, %d)\n", m_doc.GetP0(), m_doc.GetK0());
    printf("H_1: Bin(%.2f, %d)\n", m_doc.GetP1(), m_doc.GetK1());
    printf("alpha=%.2f\n", m_doc.GetAlpha());

    for (int i = 0; i < m_doc.GetPowerNPoints(); ++i) {
        int n = m_doc.GetN_min() + i * m_doc.GetN_step();
        printf("%d\t\t%.3f\n", n, m_doc.GetPower()[i]);
    }
}