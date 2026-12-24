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
    void reset();
    double step(double input_force, double dt);
    double position() const;
    double velocity() const;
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
    double x_ = 0.0;
    double v_ = 0.0;

};