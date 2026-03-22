//Brings everything algorithms together
#pragma once
#include <vector>
#include "City.h"

class TspSolver {
public:
    TspSolver(const std::vector<City>& cities);
    void solve();
    double getAnswer() const;
    std::vector<int> getPath() const;
    double getTimeDijkstraZero() const;
private:
    std::vector<City> cities;
    std::vector<std::vector<double>> dist;
    std::vector<int> path;
    double answer;
    double dijkstraZeroLast;
};