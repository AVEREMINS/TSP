//distance, distance matrix, path length
#pragma once
#include <vector>
#include "City.h"

double DistanceBC(const City& a, const City& b);

std::vector<std::vector<double>> MatrixBCD(const std::vector<City>& cities);

double LenPath(const std::vector<int>& path, const std::vector<std::vector<double>>& dist);