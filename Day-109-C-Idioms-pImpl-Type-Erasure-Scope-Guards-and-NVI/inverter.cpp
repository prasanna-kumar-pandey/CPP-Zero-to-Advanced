// Day 109 · C++ Idioms: pImpl, Type Erasure, Scope Guards and NVI — pImpl: the hidden implementation
#include "inverter.h"

#include <algorithm>
#include <sstream>
#include <vector>

struct Inverter::Impl {                            // can change freely without recompiling users of inverter.h
    std::string model;
    double ratedKw = 5.0;
    double powerKw = 0;
    std::vector<double> history;
};

Inverter::Inverter(std::string model) : impl_(std::make_unique<Impl>()) { impl_->model = std::move(model); }
Inverter::~Inverter() = default;
Inverter::Inverter(Inverter&&) noexcept = default;
Inverter& Inverter::operator=(Inverter&&) noexcept = default;

void Inverter::setPower(double kw) {
    impl_->powerKw = std::clamp(kw, 0.0, impl_->ratedKw);
    impl_->history.push_back(impl_->powerKw);
}

std::string Inverter::status() const {
    std::ostringstream os;
    os << impl_->model << ": " << impl_->powerKw << " / " << impl_->ratedKw << " kW, " << impl_->history.size() << " set-points";
    return os.str();
}
