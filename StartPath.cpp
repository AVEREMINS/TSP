#include "StartPath.h"

using namespace std;
//стартуем из города 0 и ищем непосещенный город для посещения (самый близкий) и повторяем
vector<int> nearestNeighbor(const vector<vector<double>>& dist) {
    int n = (int)dist.size();//матрица расстояний
    vector<int> path;
    vector<int> visited(n, 0);//массив посещений

    path.push_back(0);
    visited[0] = 1;

    for (int i = 1; i < n; i++) {
        int last = path.back();
        int best = -1;
        double bestDist = 1e16;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[last][v] < bestDist) {// город ещё не посещён и лучше прошлого
                bestDist = dist[last][v];
                best = v;
            }
        }

        path.push_back(best);
        visited[best] = 1;
    }

    return path;
}