// Day 004 · How C++ Becomes a Program: Preprocessor, Compiler and Linker — The implementation file
#include "energy.h"

double energyKwh(double watts, double hours) { return watts * hours / 1000.0; }

double billRupees(double units) {
    return units <= 100 ? units * 3.0 : 300.0 + (units - 100) * 6.5;
}
