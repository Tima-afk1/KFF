#include <iostream>
#include <cmath>
#include "FormFactorEngine.hpp"

int countSteps(double min, double max, double step)
{
    if (step <= 0.0 || max < min) return 1;
    return (int)std::round((max - min) / step) + 1;
}


double formFactor(const Beam& beam, double omega, double theta, double phi, double c)
{
    if (beam.particles.size() == 0)
    {
        return 0.0;
    }

    double sum_re = 0.0;
    double sum_im = 0.0;

    double nx = std::sin(theta) * std::cos(phi);
    double ny = std::sin(theta) * std::sin(phi);

    for (int j = 0; j < (int)beam.particles.size(); j++)
    {
        const Particle& p = beam.particles[j];

        if(p.vz == 0){
            continue;
        }
        double t = -p.z / p.vz;
        double xt = p.x + p.vx * t;
        double yt = p.y + p.vy * t;
        double phase = omega * (t - (nx * xt + ny * yt) / c);
        sum_re += std::cos(phase);
        sum_im += std::sin(phase);
    }

    double N = beam.particles.size();
    double F = (sum_re * sum_re + sum_im * sum_im) / (N * N);
    return F;
}


std::vector<double> computeGrid(const Beam& beam, const Config& cfg)
{
    int n_theta = countSteps(cfg.theta_min_deg, cfg.theta_max_deg, cfg.theta_step_deg);
    int n_phi = countSteps(cfg.phi_min_deg, cfg.phi_max_deg, cfg.phi_step_deg);
    int n_omega = countSteps(cfg.omega_min, cfg.omega_max, cfg.omega_step);

    std::cout << "сетка: " << n_theta << " x " << n_phi << " x " << n_omega << " = " 
        << n_theta * n_phi * n_omega << " точек" << std::endl;

    int sch_k = 0;
    std::vector<double> F(n_theta * n_phi * n_omega, 0.0);
    for (int i = 0; i < n_theta; ++i) {
        double theta = (cfg.theta_min_deg + i * cfg.theta_step_deg) * PI / 180.0;
        for (int j = 0; j < n_phi; ++j) {
            double phi = (cfg.phi_min_deg + j * cfg.phi_step_deg) * PI / 180.0;
            for (int k = 0; k < n_omega; ++k) {
                sch_k = (i * n_phi + j) * n_omega;
                double omega = cfg.omega_min + k * cfg.omega_step;
                F[sch_k + k] = formFactor(beam, omega, theta, phi, cfg.c);
            }
        }
    }
    return F;
}
