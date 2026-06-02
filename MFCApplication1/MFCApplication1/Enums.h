#pragma once

enum class GenerationMethod {
    Bernoulli = 0,        // Метод Бернулли (прямая симуляция)
    InverseFunction = 1   // Метод обратной функции (табличный)
};

enum class DisplayMode {
    Binomial = 0,      // Гистограмма биномиального распределения
    PValueECDF = 1,     // ECDF p-value
    PowerCurve = 2
};
inline GenerationMethod IntToMethod(int value) {
    switch (value) {
    case 1: return GenerationMethod::InverseFunction;
    default: return GenerationMethod::Bernoulli;
    }
}

inline int MethodToInt(GenerationMethod method) {
    switch (method) {
    case GenerationMethod::InverseFunction: return 1;
    default: return 0;
    }
}

inline DisplayMode IntToDisplayMode(int value) {
    switch (value) {
    case 1: return DisplayMode::PValueECDF;
    case 2: return DisplayMode::PowerCurve;
    default: return DisplayMode::Binomial;
    }
}

inline int DisplayModeToInt(DisplayMode mode) {
    switch (mode) {
        case DisplayMode::PValueECDF: return 1;
        case DisplayMode::PowerCurve: return 2;
        default: return 0;
    }
}
