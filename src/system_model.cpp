#include "system_model.hpp"
#include <cmath>
#include <iostream>
#include <iomanip>

SystemModel::SystemModel(double mass, double damping, double stiffness)
    : m_(mass), c_(damping), k_(stiffness) {}

double SystemModel::naturalFrequency() const {
    return std::sqrt(k_ / m_);
}

double SystemModel::dampingRatio() const {
    return c_ / (2.0 * std::sqrt(m_ * k_));
}

std::pair<std::complex<double>, std::complex<double>> SystemModel::poles() const {
    double disc = c_ * c_ - 4.0 * m_ * k_;
    double real_part = -c_ / (2.0 * m_);

    if (disc >= 0.0) {
        double root = std::sqrt(disc) / (2.0 * m_);
        return { {real_part + root, 0.0}, {real_part - root, 0.0} };
    } else {
        double imag_part = std::sqrt(-disc) / (2.0 * m_);
        return { {real_part, imag_part}, {real_part, -imag_part} };
    }
}

bool SystemModel::isStable() const {
    auto [p1, p2] = poles();
    return p1.real() < 0.0 && p2.real() < 0.0;
}

DampingType SystemModel::classify() const {
    if (!isStable() && (c_ < 0.0 || k_ < 0.0)) return DampingType::Unstable;
    double zeta = dampingRatio();
    const double eps = 1e-6;
    if (std::abs(zeta) < eps) return DampingType::Undamped;
    if (std::abs(zeta - 1.0) < eps) return DampingType::CriticallyDamped;
    if (zeta < 1.0) return DampingType::Underdamped;
    return DampingType::Overdamped;
}

void SystemModel::printSummary() const {
    auto [p1, p2] = poles();
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "G(s) = 1 / (" << m_ << "s^2 + " << c_ << "s + " << k_ << ")\n";
    std::cout << "wn   = " << naturalFrequency() << " rad/s\n";
    std::cout << "zeta = " << dampingRatio() << "\n";
    std::cout << "p1   = " << p1.real() << (p1.imag() >= 0 ? " + " : " - ")
              << std::abs(p1.imag()) << "j\n";
    std::cout << "p2   = " << p2.real() << (p2.imag() >= 0 ? " + " : " - ")
              << std::abs(p2.imag()) << "j\n";
    std::cout << "Stable: " << (isStable() ? "Yes" : "No") << "\n";

    std::string type;
    switch (classify()) {
        case DampingType::Underdamped:      type = "Underdamped"; break;
        case DampingType::CriticallyDamped: type = "Critically Damped"; break;
        case DampingType::Overdamped:       type = "Overdamped"; break;
        case DampingType::Undamped:         type = "Undamped"; break;
        case DampingType::Unstable:         type = "Unstable"; break;
    }
    std::cout << "Type: " << type << "\n";
}

void SystemModel::reset() {
    x_ = 0.0;
    v_ = 0.0;
}

double SystemModel::step(double input_force, double dt) {
    // Using semi-implicit Euler method for numerical integration
    double a = (input_force - c_ * v_ - k_ * x_) / m_;
    v_ += a * dt;
    x_ += v_ * dt;
    return x_;
}

double SystemModel::position() const {
    return x_;
}

double SystemModel::velocity() const {
    return v_;
}   
