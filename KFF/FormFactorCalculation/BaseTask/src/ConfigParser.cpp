#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include "ConfigParser.hpp"
#include "json.hpp"

using nlohmann::json;
/*static double getOr(const std::map<std::string, double>& m, const std::string& key, double def)
{
    if (m.count(key) != 0) {
        return m.at(key);
    }
    return def;
}*/

static double getOr(const json& j, const std::string& key, double def)
{
    if (j.contains(key) && j[key].is_number()) {
        return j[key].get<double>();
    }
    return def;
}


Config readConfig(const std::string& path)
{
    Config cfg;

    std::ifstream file(path);
    if (!file) {
        std::cout << "ОШИБКА: не открылся конфиг 12345" << path << std::endl;
        return cfg;
    }

    json j;
    try {
        file >> j;
    }
    catch (const std::exception& e) {
        std::cout << "ОШИБКА: не удалось распарсить JSON: " << e.what() << std::endl;
        return cfg;
    }

    cfg.coord_scale     = getOr(j, "coord_scale", 1.0);
    cfg.velocity_scale  = getOr(j, "velocity_scale", 1.0);
    cfg.c               = getOr(j, "c", 299792458.0);
    cfg.omega_min       = getOr(j, "omega_min", 1e10);
    cfg.omega_max       = getOr(j, "omega_max", 3e10);
    cfg.omega_step      = getOr(j, "omega_step", 1e10);
    cfg.theta_min_deg   = getOr(j, "theta_min_deg", 0.0);
    cfg.theta_max_deg   = getOr(j, "theta_max_deg", 90.0);
    cfg.theta_step_deg  = getOr(j, "theta_step_deg", 30.0);
    cfg.phi_min_deg     = getOr(j, "phi_min_deg", 0.0);
    cfg.phi_max_deg     = getOr(j, "phi_max_deg", 0.0);
    cfg.phi_step_deg    = getOr(j, "phi_step_deg", 1.0);

    cfg.ok = true;
    return cfg;
}


/*
Config readConfig(const std::string& path)
{
    Config cfg;
    std::map<std::string, double> values;

    std::ifstream file(path);
    if (!file) {
        std::cout << "ОШИБКА: не открылся конфиг " << path << std::endl;
        return cfg;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream iss(line);
        std::string key, eq;
        double value = 0.0;
        if (iss >> key >> eq >> value) {values[key] = value;}
    }

    cfg.coord_scale = getOr(values, "coord_scale", 1.0);
    cfg.velocity_scale = getOr(values, "velocity_scale", 1.0);
    cfg.c = getOr(values, "c", 299792458.0);
    cfg.omega_min = getOr(values, "omega_min", 1e10);
    cfg.omega_max = getOr(values, "omega_max", 3e10);
    cfg.omega_step = getOr(values, "omega_step", 1e10);
    cfg.theta_min_deg = getOr(values, "theta_min_deg", 0.0);
    cfg.theta_max_deg = getOr(values, "theta_max_deg", 90.0);
    cfg.theta_step_deg = getOr(values, "theta_step_deg", 30.0);
    cfg.phi_min_deg = getOr(values, "phi_min_deg", 0.0);
    cfg.phi_max_deg = getOr(values, "phi_max_deg", 0.0);
    cfg.phi_step_deg = getOr(values, "phi_step_deg", 1.0);

    cfg.ok = true;
    
    return cfg;
}*/