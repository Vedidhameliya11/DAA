#include <iostream>
#include <iomanip>
#include <chrono>
using namespace std;
using namespace chrono;

long long factIter(int n) {
    long long res = 1;
    for (int i = 1; i <= n; i++)
        res *= i;
    return res;
}

long long factRec(int n) {
    if (n == 0 || n == 1)
        return 1;
    return n * factRec(n - 1);
}

long long fibIter(int n) {
    long long a = 0, b = 1, c;
    for (int i = 0; i < n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return a;
}

long long fibRec(int n) {
    if (n <= 1)
        return n;
    return fibRec(n - 1) + fibRec(n - 2);
}

double measureTime(long long (*func)(int), int n) {
    auto start = high_resolution_clock::now();
    func(n);
    auto end = high_resolution_clock::now();
    return duration<double>(end - start).count();
}

int main() {
    int inputs[] = {25, 30, 35, 40, 45};

    cout << left
         << setw(6)  << "n"
         << setw(15) << "FactIter"
         << setw(15) << "FactRec"
         << setw(15) << "FibIter"
         << setw(15) << "FibRec" << endl;

    for (int n : inputs) {
        cout << left
             << setw(6)  << n
             << setw(15) << scientific << measureTime(factIter, n)
             << setw(15) << scientific << measureTime(factRec, n)
             << setw(15) << scientific << measureTime(fibIter, n)
             << setw(15) << fixed << measureTime(fibRec, n)
             << endl;
    }

    return 0;
}
