#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>
#include "City.h"
#include "TspSolver.h"
//все важные подключения библиотек (iomanip для красивого вывода)
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<City> cities(n);
    for (int i = 0; i < n; i++) {
        cin >> cities[i].x >> cities[i].y;
    }

    chrono::steady_clock::time_point startTime = chrono::steady_clock::now();

    TspSolver solver(cities);
    solver.solve();

    chrono::steady_clock::time_point finishTime = chrono::steady_clock::now();
    double passed = chrono::duration<double>(finishTime - startTime).count();

    vector<int> path = solver.getPath();

    cout << fixed << setprecision(5);
    cout << "Length: " << solver.getAnswer() << "\n";
    cout << "Path:\n";

    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i] + 1;
        if (i + 1 < (int)path.size()) {
            cout << ' ';
        }
    }

    cout << "\n";
    cout << "\n";
    cout << "Time: " << passed << "\n";

    return 0;
}