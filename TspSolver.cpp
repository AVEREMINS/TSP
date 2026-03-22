#include "TspSolver.h"
#include "Dijkstra.h"
#include "DistanceUtils.h"
#include "StartPath.h"
#include "ThreeOpt.h"
#include "TwoOpt.h"
using namespace std;

TspSolver::TspSolver(const vector<City>& cities) {
    this->cities = cities;
    dist = MatrixBCD(cities);
    answer = 0.0;
    dijkstraZeroLast = 0.0;
}

void TspSolver::solve() {
    vector<double> fromZero = DijkstraFrom(dist, 0);
    if (!fromZero.empty()) { dijkstraZeroLast = fromZero.back();}
    path = nearestNeighbor(dist);
    SecondOPT(path, dist);
    if ((int)cities.size() <= 150) { ThirdOPT(path, dist);}// Чтобы скорость программы была хороошей. Оптимизация времени выполнения (можно спокойно убрать)
    answer = LenPath(path, dist);
}

double TspSolver::getAnswer() const { return answer;}
vector<int> TspSolver::getPath() const {return path;}
double TspSolver::getTimeDijkstraZero() const { return dijkstraZeroLast;}