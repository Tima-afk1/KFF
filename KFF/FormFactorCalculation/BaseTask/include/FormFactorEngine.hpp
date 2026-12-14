#pragma once
#include <vector>
#include "Beam.hpp"
#include "ConfigParser.hpp"

inline const double PI = 3.14159265358979323846;

int countSteps(double min, double max, double step);

double formFactor(const Beam& beam, double omega, double theta, double phi, double c);

std::vector<double> computeGrid(const Beam& beam, const Config& cfg);
