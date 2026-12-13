#pragma once
#include <string>
#include <vector>
#include "Particle.hpp"

struct Beam {
    std::vector<Particle> particles;
};

Beam readBeam(const std::string& path, double coord_scale, double velocity_scale);