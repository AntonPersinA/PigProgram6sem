#pragma once

enum class GenerationMethod {
    Bernoulli,        // Метод Бернулли (прямая симуляция)
    InverseFunction   // Метод обратной функции (табличный)
};

enum class DisplayMode {
    Binomial,      // Гистограмма биномиального распределения
    PValueECDF,     // ECDF p-value
    PowerCurve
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
