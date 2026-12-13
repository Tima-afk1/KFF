#pragma once
#include <string>
#include <vector>
#include "ConfigParser.hpp"

void writeCsv(const std::string& path, const Config& cfg, const std::vector<double>& F);