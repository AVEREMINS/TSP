#include "Dijkstra.h"
#include <limits>
#include <vector>
using namespace std;

vector<double> DijkstraFrom( const vector<vector<double>>& dist,int start){
    int n = (int)dist.size();
    vector<double> best(n, numeric_limits<double>::max());
    vector<int> used(n, 0);
    best[start] = 0.0;
    for (int step = 0; step < n; step++) {
        int v = -1;
        double value = numeric_limits<double>::max();
        for (int i = 0; i < n; i++) {
            if (!used[i] && best[i] < value) {
                value = best[i];
                v = i;
            }
        }
        if (v == -1) {break;}
        used[v] = 1;
        for (int to = 0; to < n; to++) {
            if (!used[to]) {
                double next = best[v] + dist[v][to];
                if (next < best[to]) {best[to] = next;}
            }
        }
    }
    return best;
}

vector<vector<double>> DijkstraAll(const vector<vector<double>>& dist){
    int n = (int)dist.size();
    vector<vector<double>> answer(n);
    for (int i = 0; i < n; i++) {answer[i] = DijkstraFrom(dist, i);}
    return answer;
}