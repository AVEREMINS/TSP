#include "TwoOpt.h"
#include <algorithm>

using namespace std;

bool SecondOPT(vector<int>& path, const vector<vector<double>>& dist) {//меняем ребра для возможного локального улучшения
    int n = (int)path.size();
    bool changed = false;
    bool found = true;//если маршрут есть лучше

    while (found) {
        found = false;

        for (int i = 0; i < n - 1 && !found; i++) {
            for (int j = i + 2; j < n && !found; j++) {
                if (i == 0 && j == n - 1) {//циклами задаем разрез хотя бы одного города
                    continue;
                }

                int a = path[i];
                int b = path[(i + 1) % n];
                int c = path[j];
                int d = path[(j + 1) % n];

                double now = dist[a][b] + dist[c][d];
                double next = dist[a][c] + dist[b][d];

                if (next < now) {// Улучшим? (вариант обмена)
                    reverse(path.begin() + i + 1, path.begin() + j + 1);
                    found = true;
                    changed = true;
                }
            }
        }
    }

    return changed;
}