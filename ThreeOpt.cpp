#include "ThreeOpt.h"
#include "DistanceUtils.h"
#include <algorithm>

using namespace std;

bool ThirdOPT(vector<int>& path, const vector<vector<double>>& dist) {
    int n = (int)path.size();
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
                    vector<int> newPath = path;
                    // вариант 1 = перевернуть первый кусок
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
                    //ну и оба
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