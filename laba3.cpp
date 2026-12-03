#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <cmath>
#include <omp.h>
#include <windows.h>

using namespace std;

const int INF = 1000000000;

// Проста перевірка вводу цілого числа (щоб програма не ламалась від букв)
int readInt(const char* text, int minVal, int maxVal) {
    int x;
    while (true) {
        cout << text;
        if (cin >> x && x >= minVal && x <= maxVal) {
            return x;
        }
        cout << "Помилка! Введіть число від " << minVal << " до " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// ==================== ЗАВДАННЯ 1: ПОЛІНОМ (ВАРІАНТ 9) ====================
// C[i] = 0.02*A^4 - 0.03*A^3*B + 0.04*A^2*B^2 - 0.01*A*B^3 + 0.03*B^4

void runPoly(int n, int t1, int t2) {
    vector<double> A(n), B(n), C_seq(n), C_par(n);

    // 1. Заповнення масивів (час заміряємо окремо)
    double tStart = omp_get_wtime();
    mt19937 gen(42);
    uniform_real_distribution<double> dist(-10.0, 10.0);
    for (int i = 0; i < n; i++) {
        // Округлюємо до 2 знаків, щоб на калькуляторі при перевірці все збігалося точно
        A[i] = round(dist(gen) * 100.0) / 100.0;
        B[i] = round(dist(gen) * 100.0) / 100.0;
    }
    double fillTime = omp_get_wtime() - tStart;

    // 2. Послідовний розрахунок (1 потік)
    double sumSeq = 0.0;
    tStart = omp_get_wtime();
    for (int i = 0; i < n; i++) {
        double a = A[i], b = B[i];
        double a2 = a * a, a3 = a2 * a, a4 = a2 * a2;
        double b2 = b * b, b3 = b2 * b, b4 = b2 * b2;
        C_seq[i] = 0.02 * a4 - 0.03 * a3 * b + 0.04 * a2 * b2 - 0.01 * a * b3 + 0.03 * b4;
        sumSeq += C_seq[i];
    }
    double seqTime = omp_get_wtime() - tStart;

    // 3. Паралельний розрахунок (t1 потоків)
    double sumPar1 = 0.0;
    tStart = omp_get_wtime();
#pragma omp parallel for num_threads(t1) schedule(static) reduction(+:sumPar1)
    for (int i = 0; i < n; i++) {
        double a = A[i], b = B[i];
        double a2 = a * a, a3 = a2 * a, a4 = a2 * a2;
        double b2 = b * b, b3 = b2 * b, b4 = b2 * b2;
        C_par[i] = 0.02 * a4 - 0.03 * a3 * b + 0.04 * a2 * b2 - 0.01 * a * b3 + 0.03 * b4;
        sumPar1 += C_par[i];
    }
    double parTime1 = omp_get_wtime() - tStart;

    // 4. Паралельний розрахунок (t2 потоків)
    double sumPar2 = 0.0;
    tStart = omp_get_wtime();
#pragma omp parallel for num_threads(t2) schedule(static) reduction(+:sumPar2)
    for (int i = 0; i < n; i++) {
        double a = A[i], b = B[i];
        double a2 = a * a, a3 = a2 * a, a4 = a2 * a2;
        double b2 = b * b, b3 = b2 * b, b4 = b2 * b2;
        C_par[i] = 0.02 * a4 - 0.03 * a3 * b + 0.04 * a2 * b2 - 0.01 * a * b3 + 0.03 * b4;
        sumPar2 += C_par[i];
    }
    double parTime2 = omp_get_wtime() - tStart;

    // Вивід перших елементів для ручної перевірки
    int show = (n < 10) ? n : 5;
    cout << "\n--- N = " << n << " (перші " << show << " елементів) ---\n";
    cout << left << setw(5) << "i" << setw(10) << "A[i]" << setw(10) << "B[i]"
        << setw(16) << "C_seq[i]" << setw(16) << "C_par[i]" << "\n";
    for (int i = 0; i < show; i++) {
        cout << left << setw(5) << i
            << fixed << setprecision(2) << setw(10) << A[i] << setw(10) << B[i]
            << setprecision(6) << setw(16) << C_seq[i] << setw(16) << C_par[i] << "\n";
    }

    cout << fixed << setprecision(4);
    cout << "\nКонтрольна сума (1 потік):      " << sumSeq << "\n";
    cout << "Контрольна сума (" << t1 << " потоки/ів): " << sumPar1 << "\n";
    cout << "Контрольна сума (" << t2 << " потоки/ів): " << sumPar2 << "\n";

    cout << fixed << setprecision(6);
    cout << "\nЗаповнення масивів:         " << fillTime << " с\n";
    cout << "Послідовно (1 потік):       " << seqTime << " с\n";
    cout << "Паралельно (" << t1 << " потоки/ів):  " << parTime1
        << " с | Прискорення S = " << setprecision(2) << (seqTime / parTime1) << "x\n";
    cout << setprecision(6);
    cout << "Паралельно (" << t2 << " потоки/ів):  " << parTime2
        << " с | Прискорення S = " << setprecision(2) << (seqTime / parTime2) << "x\n";
}

void task1() {
    cout << "\n=== ЗАВДАННЯ 1: Поліном (Варіант 9) ===\n";
    cout << "Доступно потоків CPU: " << omp_get_max_threads() << "\n";

    int t1 = readInt("Перша кількість потоків (напр. 4 або 6): ", 1, 64);
    int t2 = readInt("Друга кількість потоків (напр. 8 або 12): ", 1, 64);

    cout << "\n1. Ввести свій розмір N\n";
    cout << "2. Серія тестів (10 000, 100 000, 1 000 000)\n";
    int mode = readInt("Ваш вибір: ", 1, 2);

    if (mode == 1) {
        int n = readInt("Введіть N (1..5000000): ", 1, 5000000);
        runPoly(n, t1, t2);
    }
    else {
        int sizes[3] = { 10000, 100000, 1000000 };
        for (int i = 0; i < 3; i++) {
            runPoly(sizes[i], t1, t2);
        }
    }
}

// ==================== ЗАВДАННЯ 2: ФЛОЙД-УОРШЕЛЛ ====================

// 10 тестових матриць 7x7 з Додатку 2
vector<vector<int>> getTestMatrix(int num) {
    switch (num) {
    case 1: return {
        {0,   INF, INF, INF, INF, INF, INF},
        {1,   0,   -1,  5,   INF, INF, INF},
        {2,   4,   0,   3,   INF, -2,  6  },
        {7,   8,   -4,  0,   INF, INF, INF},
        {INF, 10,  INF, 11,  0,   INF, 9  },
        {12,  INF, 13,  INF, 14,  0,   INF},
        {-5,  15,  INF, -6,  INF, 16,  0  }
    };
    case 2: return {
        {0,   INF, 1,   INF, 3,   INF, 4  },
        {INF, 0,   INF, 5,   INF, INF, INF},
        {2,   INF, 0,   INF, INF, -2,  6  },
        {7,   8,   INF, 0,   INF, INF, INF},
        {INF, 10,  INF, 11,  0,   INF, 9  },
        {12,  INF, 13,  INF, INF, 0,   INF},
        {-3,  14,  INF, -1,  INF, INF, 0  }
    };
    case 3: return {
        {0,   INF, 1,   INF, 15,  INF, INF},
        {INF, 0,   -1,  3,   INF, 4,   INF},
        {2,   INF, 0,   -2,  INF, INF, 6  },
        {7,   8,   5,   0,   INF, INF, INF},
        {INF, 10,  INF, 11,  0,   INF, 9  },
        {12,  INF, 13,  INF, 14,  0,   INF},
        {15,  INF, INF, -6,  INF, -3,  0  }
    };
    case 4: return {
        {0,   INF, 1,   INF, 3,   INF, 4  },
        {2,   0,   INF, 5,   INF, INF, INF},
        {-2,  INF, 0,   INF, INF, -2,  6  },
        {INF, 8,   INF, 0,   INF, INF, INF},
        {INF, INF, INF, 7,   0,   INF, 9  },
        {11,  INF, 12,  INF, INF, 0,   INF},
        {INF, -4,  INF, -1,  INF, 10,  0  }
    };
    case 5: return {
        {0,   1,   2,   7,   INF, 12,  INF},
        {INF, 0,   -1,  5,   INF, INF, INF},
        {INF, INF, 0,   3,   INF, 4,   6  },
        {INF, 8,   -4,  0,   INF, INF, INF},
        {INF, 10,  INF, 11,  0,   INF, 9  },
        {INF, INF, 13,  INF, 14,  0,   INF},
        {-5,  15,  INF, -6,  INF, 16,  0  }
    };
    case 6: return {
        {0,   2,   -5,  INF, INF, INF, 4  },
        {1,   0,   INF, 5,   INF, INF, INF},
        {3,   INF, 0,   INF, INF, -2,  6  },
        {7,   8,   INF, 0,   INF, INF, -4 },
        {INF, -1,  INF, 11,  0,   INF, 9  },
        {10,  INF, 12,  INF, INF, 0,   INF},
        {-3,  INF, INF, INF, INF, INF, 0  }
    };
    case 7: return {
        {0,   INF, INF, INF, INF, INF, INF},
        {INF, 0,   5,   INF, INF, INF, INF},
        {2,   INF, 0,   INF, INF, -2,  6  },
        {7,   8,   INF, 0,   INF, INF, INF},
        {INF, 10,  INF, INF, 0,   INF, 9  },
        {12,  INF, 13,  INF, INF, 0,   INF},
        {-5,  15,  INF, -6,  INF, INF, 0  }
    };
    case 8: return {
        {0,   INF, 1,   INF, 3,   INF, 4  },
        {INF, 0,   INF, INF, INF, INF, INF},
        {2,   INF, 0,   INF, INF, -2,  6  },
        {7,   8,   INF, 0,   INF, INF, INF},
        {INF, 10,  INF, 11,  0,   INF, 9  },
        {INF, INF, INF, INF, INF, 0,   INF},
        {-3,  14,  INF, -1,  INF, INF, 0  }
    };
    case 9: return {
        {0,   INF, 1,   INF, 3,   INF, 4  },
        {INF, 0,   2,   5,   INF, 7,   INF},
        {INF, 12,  0,   INF, INF, -2,  6  },
        {INF, 8,   INF, 0,   13,  INF, INF},
        {INF, 10,  INF, 11,  0,   -3,  9  },
        {INF, INF, INF, INF, INF, 0,   INF},
        {INF, 14,  INF, -1,  INF, INF, 0  }
    };
    default: return {
        {0,   INF, INF, INF, 3,   INF, 4  },
        {INF, 0,   -1,  INF, INF, INF, INF},
        {2,   5,   0,   INF, 8,   -2,  6  },
        {7,   INF, 12,  0,   INF, 11,  INF},
        {INF, 1,   INF, 10,  0,   INF, 9  },
        {INF, INF, INF, -4,  INF, 0,   INF},
        {8,   INF, -3,  10,  INF, INF, 0  }
    };
    }
}

void initMatrices(const vector<vector<int>>& graph,
    vector<vector<int>>& dist,
    vector<vector<int>>& nextV) {
    int n = (int)graph.size();
    dist = graph;
    nextV.assign(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && graph[i][j] != INF) {
                nextV[i][j] = j;
            }
        }
    }
}

// Послідовний Флойд-Уоршелл
double floydSeq(const vector<vector<int>>& graph,
    vector<vector<int>>& dist,
    vector<vector<int>>& nextV) {
    int n = (int)graph.size();
    initMatrices(graph, dist, nextV);

    double tStart = omp_get_wtime();
    for (int k = 0; k < n; k++) {
        vector<int> rowK = dist[k];
        for (int i = 0; i < n; i++) {
            if (dist[i][k] == INF) continue;
            int dik = dist[i][k];
            for (int j = 0; j < n; j++) {
                if (rowK[j] == INF) continue;
                long long nd = (long long)dik + rowK[j];
                if (nd < -INF) nd = -INF;
                if (nd < dist[i][j]) {
                    dist[i][j] = (int)nd;
                    nextV[i][j] = nextV[i][k];
                }
            }
        }
    }
    return omp_get_wtime() - tStart;
}

// Паралельний Флойд-Уоршелл (OpenMP) із заміром часу кожного потока
double floydPar(const vector<vector<int>>& graph,
    vector<vector<int>>& dist,
    vector<vector<int>>& nextV,
    int numThreads,
    vector<double>& threadTimes) {
    int n = (int)graph.size();
    initMatrices(graph, dist, nextV);
    threadTimes.assign(numThreads, 0.0);
    vector<int> rowK(n);

    double totalStart = omp_get_wtime();

#pragma omp parallel num_threads(numThreads)
    {
        int tid = omp_get_thread_num();
        double tStart = omp_get_wtime();

        for (int k = 0; k < n; k++) {
            // Один потік копіює k-й рядок, щоб не було race condition на від'ємних циклах
#pragma omp single
            {
                rowK = dist[k];
            }

            // Паралелимо цикл по рядках i (цикл по k паралелити не можна через залежність даних)
#pragma omp for schedule(static)
            for (int i = 0; i < n; i++) {
                if (dist[i][k] == INF) continue;
                int dik = dist[i][k];
                for (int j = 0; j < n; j++) {
                    if (rowK[j] == INF) continue;
                    long long nd = (long long)dik + rowK[j];
                    if (nd < -INF) nd = -INF;
                    if (nd < dist[i][j]) {
                        dist[i][j] = (int)nd;
                        nextV[i][j] = nextV[i][k];
                    }
                }
            }
        }

        threadTimes[tid] = omp_get_wtime() - tStart;
    }

    return omp_get_wtime() - totalStart;
}

void printMatrix(const vector<vector<int>>& m, const char* title, bool isDist) {
    int n = (int)m.size();
    cout << "\n" << title << ":\n";
    cout << setw(6) << " ";
    for (int j = 0; j < n; j++) cout << setw(6) << (j + 1);
    cout << "\n";

    for (int i = 0; i < n; i++) {
        cout << setw(4) << (i + 1) << " |";
        for (int j = 0; j < n; j++) {
            if (isDist) {
                if (m[i][j] == INF) cout << setw(6) << "INF";
                else if (m[i][j] <= -INF) cout << setw(6) << "-INF";
                else cout << setw(6) << m[i][j];
            }
            else {
                if (m[i][j] == -1) cout << setw(6) << "-";
                else cout << setw(6) << (m[i][j] + 1);
            }
        }
        cout << "\n";
    }
}

void printPath(int u, int v, const vector<vector<int>>& dist, const vector<vector<int>>& nextV) {
    int n = (int)dist.size();
    cout << "\nШлях " << (u + 1) << " -> " << (v + 1) << ":\n";

    if (dist[u][v] == INF) {
        cout << "Шляху не існує.\n";
        return;
    }
    // Перевірка на від'ємний цикл, щоб цикл while не завис
    for (int k = 0; k < n; k++) {
        if (dist[u][k] != INF && dist[k][v] != INF && dist[k][k] < 0) {
            cout << "На шляху є цикл від'ємної ваги (через вершину " << (k + 1) << ").\n";
            return;
        }
    }

    cout << "Мінімальна відстань: " << dist[u][v] << "\n";
    cout << "Маршрут: " << (u + 1);
    int curr = u, steps = 0;
    while (curr != v && steps++ <= n) {
        curr = nextV[curr][v];
        if (curr == -1) break;
        cout << " -> " << (curr + 1);
    }
    cout << "\n";
}

void task2() {
    cout << "\n=== ЗАВДАННЯ 2: Алгоритм Флойда-Уоршелла ===\n";
    cout << "1. Тестові матриці з Додатку 2 (Тести 1..10, 7x7)\n";
    cout << "2. Випадковий граф для заміру часу (наприклад, 400x400)\n";
    int src = readInt("Ваш вибір: ", 1, 2);

    vector<vector<int>> graph;
    double fillTime = 0.0;

    if (src == 1) {
        int testNum = readInt("Номер тесту (1..10): ", 1, 10);
        graph = getTestMatrix(testNum);
    }
    else {
        int n = readInt("Кількість вершин N (напр. 300..500): ", 2, 1500);
        double tStart = omp_get_wtime();
        graph.assign(n, vector<int>(n, INF));
        mt19937 gen(123);
        uniform_int_distribution<int> wDist(1, 50);
        uniform_int_distribution<int> chance(0, 99);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) graph[i][j] = 0;
                else if (chance(gen) < 70) graph[i][j] = wDist(gen);
            }
        }
        fillTime = omp_get_wtime() - tStart;
    }

    int n = (int)graph.size();
    int t1 = readInt("Перша кількість потоків (напр. 4 або 6): ", 1, 64);
    int t2 = readInt("Друга кількість потоків (напр. 8 або 12): ", 1, 64);

    cout << "\nРежим пошуку:\n";
    cout << "1. Для всіх вершин (дві матриці)\n";
    cout << "2. Для конкретної пари вершин (u -> v)\n";
    int mode = readInt("Ваш вибір: ", 1, 2);

    int u = 0, v = 0;
    if (mode == 2) {
        u = readInt("Початкова вершина u: ", 1, n) - 1;
        v = readInt("Кінцева вершина v: ", 1, n) - 1;
    }

    vector<vector<int>> distSeq, nextSeq, distPar1, nextPar1, distPar2, nextPar2;
    vector<double> times1, times2;

    double timeSeq = floydSeq(graph, distSeq, nextSeq);
    double timePar1 = floydPar(graph, distPar1, nextPar1, t1, times1);
    double timePar2 = floydPar(graph, distPar2, nextPar2, t2, times2);

    // Перевірка, чи є від'ємні цикли на головній діагоналі
    for (int i = 0; i < n; i++) {
        if (distSeq[i][i] < 0) {
            cout << "\n[УВАГА] У графі є цикл від'ємної ваги!\n";
            break;
        }
    }

    if (mode == 1) {
        if (n <= 15) {
            printMatrix(distPar1, "Матриця мінімальних відстаней", true);
            printMatrix(nextPar1, "Матриця найкоротших шляхів (наступна вершина)", false);
        }
        else {
            cout << "\nМатриця завелика для виводу (" << n << "x" << n << ").\n";
        }
    }
    else {
        printPath(u, v, distPar1, nextPar1);
    }

    cout << "\n--- Заміри часу (N = " << n << ") ---\n";
    cout << fixed << setprecision(6);
    if (src == 2) cout << "Генерація матриці:         " << fillTime << " с\n";
    cout << "Послідовно (1 потік):      " << timeSeq << " с\n";

    cout << "\nПаралельно (" << t1 << " потоки/ів): " << timePar1
        << " с | Прискорення S = " << setprecision(2) << (timeSeq / timePar1) << "x\n" << setprecision(6);
    for (int i = 0; i < t1; i++) cout << "  Потік " << i << ": " << times1[i] << " с\n";

    cout << "\nПаралельно (" << t2 << " потоки/ів): " << timePar2
        << " с | Прискорення S = " << setprecision(2) << (timeSeq / timePar2) << "x\n" << setprecision(6);
    for (int i = 0; i < t2; i++) cout << "  Потік " << i << ": " << times2[i] << " с\n";
}

int main() {
    // Кодування Windows-1251 для Visual Studio, щоб українські літери відображались коректно
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    while (true) {
        cout << "\n========================================\n";
        cout << " Лабораторна робота №3 (OpenMP, вар. 9)\n";
        cout << " Потоків CPU: " << omp_get_max_threads() << "\n";
        cout << "========================================\n";
        cout << "1. Завдання 1 (Поліном)\n";
        cout << "2. Завдання 2 (Флойд-Уоршелл)\n";
        cout << "0. Вихід\n";

        int choice = readInt("Ваш вибір: ", 0, 2);
        if (choice == 0) break;
        if (choice == 1) task1();
        if (choice == 2) task2();
    }

    return 0;
}
