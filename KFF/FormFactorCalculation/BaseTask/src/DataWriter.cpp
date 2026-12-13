#include <iostream>
#include <fstream>
#include <iomanip>
#include "DataWriter.hpp"
#include "FormFactorEngine.hpp"


void writeCsv(const std::string& path, const Config& cfg, const std::vector<double>& F)
{


    int n_theta = countSteps(cfg.theta_min_deg, cfg.theta_max_deg, cfg.theta_step_deg);
    int n_phi = countSteps(cfg.phi_min_deg, cfg.phi_max_deg, cfg.phi_step_deg);
    int n_omega = countSteps(cfg.omega_min, cfg.omega_max, cfg.omega_step);




    std::ofstream out(path);
    if (!out) { std::cout << "не могу создать " << path << std::endl; return; }
    out << "theta_deg,phi_deg,omega,F\n";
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
}
