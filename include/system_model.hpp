#pragma once

#include <complex>
#include <string>
#include <utility>

enum class DampingType {
    Underdamped,
    CriticallyDamped,
    Overdamped,
    Undamped,
    Unstable
};

class SystemModel {
public:
    SystemModel(double mass, double damping, double stiffness);

    double naturalFrequency() const;
    double dampingRatio() const;
    std::pair<std::complex<double>, std::complex<double>> poles() const;
    DampingType classify() const;
    bool isStable() const;
    void printSummary() const;

private:
    double m_;
    double c_;
    double k_;
};