#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>
//все важные подключения библиотек (iomanip для красивого вывода)
using namespace std;
struct City { 
    double x;
    double y;
};

double DistanceBC(const City& a, const City& b) {
    double dx = a.x-b.x;
    double dy = a.y-b.y;
    return sqrt(dx*dx + dy*dy);
} //Расстояние

vector<vector<double>> MatrixBCD(const vector<City>& Citys) {
    int n = (int)Citys.size();
    vector<vector<double>> dist(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            double value = DistanceBC(Citys[i],Citys[j]);
            dist[i][j] = value;
            dist[j][i] = value;
        }
    }
    return dist;
} // Матрица расстояний (between cities distance)

double LenPath(const vector<int>& path, const vector<vector<double>>& dist) { // длина маршрута
    int n = (int)path.size(); //можно и без int , но на всякий случай оставлю
    double sum = 0.0; //Конкретно тут храним длину
    for (int i = 0; i < n; i++){ 
        int a = path[i];
        int b = path[(i+1) % n];// берем следующий город, если конец то вернуться в 0
        sum += dist[a][b];
    }
    return sum;
}

vector<int> nearestNeighbor(const vector<vector<double>>& dist) {
//стартуем из города 0 и ищем непосещенный город для посещения (самый близкий) и повторяем
    int n = dist.size(); //матрица расстояний
    vector<int> path; vector<int> visited(n, 0); //массив посещений
    path.push_back(0); visited[0] = 1;
    for (int i = 1; i < n; i++) {
        int last = path.back();
        int best = -1;
        double bestDist = 1e16;
        for (int v = 0; v < n; v++){
            if (!visited[v] && dist[last][v] < bestDist) { // город ещё не посещён и лучше прошлого
                bestDist = dist[last][v];
                best = v;
            }
        }
        path.push_back(best);
        visited[best] = 1;
    }
    return path;
}

bool SecondOPT(vector<int>& path, const vector<vector<double>>& dist) { //меняем ребра для возможного локального улучшения
    int n = path.size();
    bool changed = false;
    bool found = true; //если маршрут есть лучше

    while (found) {
        found = false;
        for (int i = 0; i < n - 1 && !found; i++) {
            for (int j = i + 2; j < n && !found; j++) { //циклами задаем разрез хотя бы одного города
                if (i == 0 && j == n - 1) {
                    continue;
                }
                int a = path[i];
                int b = path[(i + 1) % n];
                int c = path[j];
                int d = path[(j + 1) % n];
                double now = dist[a][b] + dist[c][d];
                double next = dist[a][c] + dist[b][d];

                if (next<now) { // Улучшим? (вариант обмена)
                    reverse(path.begin() + i + 1, path.begin() + j + 1); // 2-opt
                    found = true;
                    changed = true;
                }
            }
        }
    }
    return changed;
}

bool ThirdOPT(vector<int>& path, const vector<vector<double>>& dist) {
    int n = path.size();
    bool changed = false;
    bool improvementFound = true;
    // продолжаем, пока находим улучшения
    while (improvementFound) {
        improvementFound = false;
        double bestLength = LenPath(path, dist);
        vector<int> bestPath = path;

        // выбираем три места разреза маршрута
        for (int i = 0; i < n - 5 && !improvementFound; i++) {
            for (int j = i + 2; j < n - 3 && !improvementFound; j++) {
                for (int k = j + 2; k < n - 1 && !improvementFound; k++) {

                    // вариант 1 = перевернуть первый кусок
                    vector<int> newPath = path;
                    reverse(newPath.begin() + i + 1, newPath.begin() + j + 1);
                    double firstLength = LenPath(newPath, dist);

                    if (firstLength < bestLength) {
                        bestLength = firstLength;
                        bestPath = newPath;
                        improvementFound = true;
                    }

                    // вариант 2 = перевернуть второй кусок
                    if (!improvementFound) {
                        newPath = path;
                        reverse(newPath.begin() + j + 1, newPath.begin() + k + 1);
                        double secondLength = LenPath(newPath, dist);

                        if (secondLength < bestLength) {
                            bestLength = secondLength;
                            bestPath = newPath;
                            improvementFound = true;
                        }
                    }

                    // вариант 3 = перевернуть оба куска
                    if (!improvementFound) {
                        newPath = path;
                        reverse(newPath.begin() + i + 1, newPath.begin() + j + 1);
                        reverse(newPath.begin() + j + 1, newPath.begin() + k + 1);
                        double thirdLength = LenPath(newPath, dist);

                        if (thirdLength < bestLength) {
                            bestLength = thirdLength;
                            bestPath = newPath;
                            improvementFound = true;
                        }
                    }
                }
            }
        }
        if (improvementFound) {
            path = bestPath;
            changed = true;
        }
    }
    return changed;
}

int main() {
    int n;
    cin >> n;

    vector<City> cities(n);
    for (int i = 0; i < n; i++) {
        cin >> cities[i].x >> cities[i].y; // считываем координаты города и заполняем их все в массив
    }

    chrono::steady_clock::time_point startTime = chrono::steady_clock::now();//начали

    vector<vector<double>> dist = MatrixBCD(cities); 
    vector<int> path = nearestNeighbor(dist);
    SecondOPT(path, dist);
    if (n <= 150) { // Чтобы скорость программы была хороошей. Оптимизация времени выполнения (можно спокойно убрать)
        ThirdOPT(path, dist);
    }

    double answer = LenPath(path, dist);
    chrono::steady_clock::time_point finishTime = chrono::steady_clock::now(); //закончили
    double passed = chrono::duration<double>(finishTime - startTime).count();
    cout << fixed << setprecision(5);
    cout << "Length: " << answer << "\n"; //Длина маршрута

    cout << "Path:\n";// путь по городам
    for (int i = 0; i < n; i++) {
        cout << path[i] + 1;
        if (i + 1 < n) {
            cout << ' ';
        }
    }
    cout << "\n";
    cout << "Time: " << passed << "\n";

    return 0;
}
