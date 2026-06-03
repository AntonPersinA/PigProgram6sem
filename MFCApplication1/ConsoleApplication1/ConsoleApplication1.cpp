// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include "../MFCApplication1/Distribution.h"
#include "../MFCApplication1/SampleBernulli.h"
#include "../MFCApplication1/SampleTable.h"
#include "../MFCApplication1/Chi2Histogram.h"
#include "Doc.h"
#include "View.h"

// Helper to print arrays nicely
void PrintArray(const int* data, int size, const char* title) {
    std::cout << title << ":\n";
    for (int i = 0; i < size && i < 20; ++i) // show first 20
        std::cout << data[i] << " ";
    if (size > 20) std::cout << "...";
    std::cout << "\n\n";
}

// ============================================================================
// 1. HOW TO CREATE AND USE A BINOMIAL DISTRIBUTION
// ============================================================================
void HowTo_Distribution() {
    std::cout << "\n=== 1. Distribution (Binomial) ===\n";

    // Create binomial distribution Bin(p=0.7, n=10)
    Distribution binom(0.7, 10);

    // Print parameters
    std::cout << "Distribution: " << binom.GetName() << "\n";
    std::cout << "p = " << binom.GetP() << ", n = " << binom.GetNumTries() << "\n";

    // Get theoretical probabilities for k = 0..10
    std::cout << "Theoretical probabilities P(X=k):\n";
    for (int k = 0; k <= binom.GetNumTries(); ++k) {
        double prob = binom.GetTheoreticalProb(k);
        std::cout << "k=" << k << " : " << std::fixed << std::setprecision(6) << prob << "\n";
    }

    // Change parameters
    binom.SetParams(0.3, 5);
    std::cout << "\nAfter SetParams(p=0.3, n=5):\n";
    for (int k = 0; k <= 5; ++k) {
        std::cout << "k=" << k << " : " << binom.GetTheoreticalProb(k) << "\n";
    }
}

// ============================================================================
// 2. HOW TO GENERATE A SAMPLE USING BERNOULLI METHOD
// ============================================================================
void HowTo_SampleBernoulli() {
    std::cout << "\n=== 2. SampleBernoulli ===\n";

    Distribution dist(0.6, 8); // Bin(0.6, 8)
    SampleBernulli sampler(10, dist); // 10 observations

    sampler.Simulate();
    const int* data = sampler.GetData();

    PrintArray(data, sampler.GetSize(), "Bernoulli sample (10 values)");

    // Resample with different size
    sampler.SetSize(5);
    sampler.Simulate();
    PrintArray(sampler.GetData(), sampler.GetSize(), "After SetSize(5)");
}

// ============================================================================
// 3. HOW TO GENERATE A SAMPLE USING INVERSE TRANSFORM (TABLE METHOD)
// ============================================================================
void HowTo_SampleTable() {
    std::cout << "\n=== 3. SampleTable (Inverse Transform) ===\n";

    Distribution dist(0.4, 7); // Bin(0.4, 7)
    SampleTable sampler(12, dist); // 12 observations

    sampler.Simulate();
    PrintArray(sampler.GetData(), sampler.GetSize(), "Table method sample");

    // Works even for p > 0.5 (automatically handled)
    dist.SetParams(0.9, 10);
    sampler.SetDistribution(dist);
    sampler.SetSize(8);
    sampler.Simulate();
    PrintArray(sampler.GetData(), sampler.GetSize(), "Sample with p=0.9, n=10");
}

// ============================================================================
// 4. HOW TO PERFORM CHI-SQUARED TEST USING Chi2Histogram
// ============================================================================
void HowTo_Chi2Histogram() {
    std::cout << "\n=== 4. Chi2Histogram ===\n";

    // Generate sample from Bin(0.5, 10)
    Distribution nullDist(0.5, 10);
    Distribution altDist(0.54, 10); // different – to see rejection

    SampleBernulli sample(100, altDist); // sample from H1
    sample.Simulate();

    // Build histogram under H0 (theoretical distribution)
    Chi2Histogram hist;
    hist.SetData(&sample, nullDist);
    std::cout << "Initial bins: " << hist.GetNumBins() << "\n";

    // Merge bins with theoretical freq < 5
    hist.MergeBins();
    std::cout << "After merging: " << hist.GetNumBins() << " bins\n";

    // Compute chi-squared statistic
    hist.CalcChi();
    std::cout << "Chi^2 = " << hist.GetChiStat() << "\n";
    std::cout << "df = " << hist.GetDegreesOfFreedom() << "\n";
    std::cout << "p-value = " << hist.GetPLevel() << "\n";

    if (hist.GetPLevel() < 0.05)
        std::cout << "Result: Reject H0 (p < 0.05)\n";
    else
        std::cout << "Result: Cannot reject H0\n";
}

// ============================================================================
// 5. HOW TO USE ConsoleDoc – manage hypothesis testing logic
// ============================================================================
void HowTo_ConsoleDoc() {
    std::cout << "\n=== 5. ConsoleDoc – Document Logic ===\n";

    ConsoleDoc doc;

    // Set model parameters
    doc.SetModelParams(0.6, 8, 100, GenerationMethod::Bernoulli);
    std::cout << "Model set: p1=" << doc.GetP1() << ", k1=" << doc.GetK1()
        << ", n_bin=" << doc.GetNBin() << "\n";

    // Regenerate sample and show histogram data
    doc.RegenerateSample();
    std::cout << "Histogram bins (merged): " << doc.GetNumBins() << "\n";

    // Set hypothesis H0 vs H1 and generate p-values for ECDF
    doc.SetHypothesisParams(0.5, 10, 0.55, 10, 100, 10000, GenerationMethod::InverseFunction);
    doc.GeneratePValues();
    std::cout << "Generated " << doc.GetNPVals() << " p-values\n";
    std::cout << "KS max diff = " << doc.GetMaxDiff() << "\n";
    std::cout << "Uniform? " << (doc.IsUniform() ? "Yes" : "No") << "\n";

    // Set power calculation parameters
    doc.SetPowerParams(0.5, 10, 0.54, 10,
        30, 150, 20,  // n_min, n_max, n_step
        0.05,         // alpha
        GenerationMethod::Bernoulli);
    doc.GeneratePowerFromN();
    std::cout << "Power curve points: " << doc.GetPowerNPoints() << "\n";
    const double* power = doc.GetPower();
    if (power) {
        std::cout << "Power values:\n";
        for (int i = 0; i < doc.GetPowerNPoints(); ++i) {
            int n = doc.GetN_min() + i * doc.GetN_step();
            std::cout << "n=" << n << " -> power=" << power[i] << "\n";
        }
    }
}

// ============================================================================
// 6. HOW TO USE ConsoleView
// ============================================================================
void HowTo_ConsoleView() {
    std::cout << "\n=== 6. ConsoleView (Interactive Mode) ===\n";
    std::cout << "You can run interactive menu by calling view.Run()\n";
    std::cout << "Example:\n";
    std::cout << "  ConsoleView view;\n";
    std::cout << "  view.Run();\n";
    std::cout << "But for automation, we prefer direct Doc calls as above.\n";
}


int main() {
    std::cout << std::fixed << std::setprecision(5);

    HowTo_Distribution();
    HowTo_SampleBernoulli();
    HowTo_SampleTable();
    HowTo_Chi2Histogram();
    HowTo_ConsoleDoc();
    HowTo_ConsoleView();

    std::cout << "\n=== All demonstrations completed successfully ===\n";
    return 0;
}