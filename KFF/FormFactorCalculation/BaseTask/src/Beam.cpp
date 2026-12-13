#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "Beam.hpp"

Beam readBeam(const std::string& path, double coord_scale, double velocity_scale)
{
    Beam beam;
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
            beam.particles.push_back(p);
        }
        else {
            std::cout << "ОШИБКА: неправильная характеристика частицы: строка файла пучка " << number_of_line << std::endl;
        }
    }
    return beam;
}