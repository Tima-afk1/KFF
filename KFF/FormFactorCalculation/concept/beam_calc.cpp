#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>

const double PI = 3.14159265358979323846;

struct Particle
{
    double x, y, z;
    double vx, vy, vz;
};

// Считает F для одного (omega, theta, phi). Углы в РАДИАНАХ
double formFactor(const std::vector<Particle>& beam, double omega, double theta, double phi, double c)
{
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

    if (beam.size() == 0)
    {
        return 0.0;
    }
    double N = beam.size();
    double F = (sum_re * sum_re + sum_im * sum_im) / (N * N);
    return F;
}

int main()
{
    double c_real = 299792458.0;
    std::vector<Particle> test;
    double omega = 1e10;
    std::cout << std::setprecision(12);

    for (double theta_deg = 30.0; theta_deg <= 90.0; theta_deg += 90.0)
    {
        double theta = theta_deg * PI / 180.0;
        double F = formFactor(test, omega, theta, 50.0 * PI / 180.0, c_real);
        std::cout << "theta = " << theta_deg << "   F = " << F << std::endl;
    }
    return 0;
}