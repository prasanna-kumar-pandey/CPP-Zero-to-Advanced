// Day 109 · C++ Idioms: pImpl, Type Erasure, Scope Guards and NVI — pImpl: the public header
#pragma once
#include <memory>
#include <string>

class Inverter {
public:
    explicit Inverter(std::string model);
    ~Inverter();                                   // defined in the .cpp where Impl is complete
    Inverter(Inverter&&) noexcept;
    Inverter& operator=(Inverter&&) noexcept;
    void setPower(double kw);
    std::string status() const;
private:
    struct Impl;                                   // only declared: users never see the details
    std::unique_ptr<Impl> impl_;
};
