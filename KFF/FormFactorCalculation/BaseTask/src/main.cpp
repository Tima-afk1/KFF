#include <iostream>
#include <string>
#include <vector>
#include "ConfigParser.hpp"
#include "Beam.hpp"
#include "FormFactorEngine.hpp"
#include "DataWriter.hpp"


int main(int argc, char* argv[])
{
    std::string configPath = (argc > 1) ? argv[1] : "config.json";
    std::string beamPath = (argc > 2) ? argv[2] : "beam.txt";
    std::string outPath = (argc > 3) ? argv[3] : "result.csv";

    Config cfg = readConfig(configPath);
    if (!cfg.ok) { std::cout << "Конфиг не прочитан, остановка" << std::endl; return 1; }

    Beam beam = readBeam(beamPath, cfg.coord_scale, cfg.velocity_scale);

    if (beam.particles.empty()) {
        std::cout << "Пучок пустой: проверьте путь и формат таблицы" << std::endl;
        return 1;
    }
    std::cout << "частиц: " << beam.particles.size() << std::endl;

    std::vector<double> F = computeGrid(beam, cfg);
    writeCsv(outPath, cfg, F);
    std::cout << "Записано в файл " << outPath << std::endl;

    return 0;
}