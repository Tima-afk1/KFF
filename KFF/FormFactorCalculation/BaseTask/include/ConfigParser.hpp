#pragma once
#include <string>

struct Config {
    double coord_scale = 1.0; // значения по умолчанию, если в файле параметра нет
    double velocity_scale = 1.0;
    double c = 299792458.0;

    double omega_min = 1e10, omega_max = 3e10, omega_step = 1e10;
    double theta_min_deg = 0.0, theta_max_deg = 90.0, theta_step_deg = 30.0;
    double phi_min_deg = 0.0, phi_max_deg = 0.0, phi_step_deg = 1.0;

    bool ok = false;
};

Config readConfig(const std::string& path);