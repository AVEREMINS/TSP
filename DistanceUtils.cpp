#include "DistanceUtils.h"
#include <cmath>

using namespace std;

double DistanceBC(const City& a, const City& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
} //Расстояние

vector<vector<double>> MatrixBCD(const vector<City>& cities) {
    int n = (int)cities.size();
    vector<vector<double>> dist(n, vector<double>(n, 0.0));

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double value = DistanceBC(cities[i], cities[j]);
            dist[i][j] = value;
            dist[j][i] = value;
        }
    }

    return dist;
}// Матрица расстояний (between cities distance)

double LenPath(const vector<int>& path, const vector<vector<double>>& dist) {
    int n = (int)path.size();//можно и без int , но на всякий случай оставлю
    double sum = 0.0;//Конкретно тут храним длину

    for (int i = 0; i < n; i++) {
        int a = path[i];
        int b = path[(i + 1) % n];// берем следующий город, если конец то вернуться в 0
        sum += dist[a][b];
    }

    return sum;
}