#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <cmath>

const double PI = 3.14159265358979323846;

struct Particle {
    double x, y, z;
    double vx, vy, vz;
};


struct Config {
    double coord_scale = 1.0; // значения по умолчанию, если в файле параметра нет
    double velocity_scale = 1.0;
    double c = 299792458.0;

    double omega_min = 1e10, omega_max = 3e10, omega_step = 1e10;
    double theta_min_deg = 0.0, theta_max_deg = 90.0, theta_step_deg = 30.0;
    double phi_min_deg = 0.0, phi_max_deg = 0.0, phi_step_deg = 1.0;
};


// Достаёт значение из словаря, а если ключа нет — возвращает значение по умолчанию.
double getOr(const std::map<std::string, double>& m, const std::string& key, double def)
{
    if (m.count(key) != 0) {
        return m.at(key);
    }
    return def;
}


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

    return cfg;
}


std::vector<Particle> readBeam(const std::string& path, double coord_scale, double velocity_scale)
{
    std::vector<Particle> beam;
    std::ifstream file(path);
    if (!file) {
        std::cout << "ОШИБКА: не открылся файл пучка " << path << std::endl;
        return beam;
    }

    std::string line;
    int number_of_line = 0;
    while(std::getline(file, line)) {
        number_of_line += 1;
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::istringstream iss(line);
        Particle p;
        if (iss >> p.x >> p.y >> p.z >> p.vx >> p.vy >> p.vz) {
            p.x *= coord_scale;
            p.y *= coord_scale;
            p.z *= coord_scale;
            p.vx *= velocity_scale;
            p.vy *= velocity_scale;
            p.vz *= velocity_scale;
            beam.push_back(p);
        }
        else {
            std::cout << "ОШИБКА: неправильная характеристика частицы: строка файла пучка " << number_of_line << std::endl;
        }
    }
    return beam;
}


// Считает F для одного (omega, theta, phi). Углы в РАДИАНАХ.
double formFactor(const std::vector<Particle>& beam, double omega, double theta, double phi, double c)
{
    if (beam.size() == 0)
    {
        return 0.0;
    }

    double sum_re = 0.0;
    double sum_im = 0.0;

    double nx = sin(theta) * cos(phi);
    double ny = sin(theta) * sin(phi);

    for (int j = 0; j < (int)beam.size(); j++)
    {
        const Particle& p = beam[j];
        double t = -p.z / p.vz;
        double xt = p.x + p.vx * t;
        double yt = p.y + p.vy * t;
        double phase = omega * (t - (nx * xt + ny * yt) / c);
        sum_re += cos(phase);
        sum_im += sin(phase);
    }

    double N = beam.size();
    double F = (sum_re * sum_re + sum_im * sum_im) / (N * N);
    return F;
}


int countSteps(double min, double max, double step)
{
    if (step <= 0.0 || max < min) return 1;
    return (int)std::round((max - min) / step) + 1;
}


int main()
{
    Config cfg = readConfig("config_test.txt");
    std::vector<Particle> beam = readBeam("beam_test.txt", cfg.coord_scale, cfg.velocity_scale);
    if (beam.empty()) {std::cout << "пучок пустой\n"; return 1;}
    
    int n_theta = countSteps(cfg.theta_min_deg, cfg.theta_max_deg, cfg.theta_step_deg);
    int n_phi = countSteps(cfg.phi_min_deg, cfg.phi_max_deg, cfg.phi_step_deg);
    int n_omega = countSteps(cfg.omega_min, cfg.omega_max, cfg.omega_step);

    std::cout << "сетка: " << n_theta << " x " << n_phi << " x " << n_omega << " = " 
        << n_theta * n_phi * n_omega << " точек" << std::endl;

    std::vector<double> F(n_theta * n_phi * n_omega, 0.0);
    for (int i = 0; i < n_theta; ++i) {
        double theta = (cfg.theta_min_deg + i * cfg.theta_step_deg) * PI / 180.0;
        for (int j = 0; j < n_phi; ++j) {
            double phi = (cfg.phi_min_deg + j * cfg.phi_step_deg) * PI / 180.0;
            for (int k = 0; k < n_omega; ++k) {
                double omega = cfg.omega_min + k * cfg.omega_step;
                F[(i * n_phi + j) * n_omega + k] = formFactor(beam, omega, theta, phi, cfg.c);
            }
        }
    }

    std::ofstream out("result.csv");
    if (!out) { std::cout << "не могу создать result.csv" << std::endl; return 1; }
    out << "theta_deg,phi_deg,omega,F\n";                 // шапка
    out << std::setprecision(10);
    for (int i = 0; i < n_theta; ++i) {
        double theta_deg = (cfg.theta_min_deg + i * cfg.theta_step_deg);
        for (int j = 0; j < n_phi; ++j) {
            double phi_deg = (cfg.phi_min_deg + j * cfg.phi_step_deg);
            for (int k = 0; k < n_omega; ++k) {
                double omega = cfg.omega_min + k * cfg.omega_step;
                out << theta_deg << "," << phi_deg << "," << omega << "," << F[(i * n_phi + j) * n_omega + k] << '\n';
            }
        }
    }
    // ... out << theta_deg << "," << phi_deg << "," << omega << "," << F << "\n";

    double fmin = 1e30;
    double fmax = -1e30;
    for (int i = 0; i < (int)F.size(); i++) {
        if (F[i] < fmin) fmin = F[i];
        if (F[i] > fmax) fmax = F[i];
    }

    std::cout << "min F = " << fmin << " max F = " << fmax << std::endl;

    std::cout << std::setprecision(12);
    std::cout << "частиц прочитано: " << beam.size() << std::endl;
    std::cout << "c = " << cfg.c << std::endl;
    std::cout << "omega: " << cfg.omega_min << " .. " << cfg.omega_max << " шаг " << cfg.omega_step << std::endl;
    std::cout << "theta: " << cfg.theta_min_deg << " .. " << cfg.theta_max_deg << " шаг " << cfg.theta_step_deg << std::endl;

    return 0;
}