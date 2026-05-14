#include <bits/stdc++.h>
#include <iomanip>
using namespace std;
using namespace chrono;

using Matrix = vector<vector<long long>>;

Matrix add(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

Matrix subtract(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

Matrix normalMultiply(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

Matrix multiply(const Matrix &A, const Matrix &B) {
    int n = A.size();

    if (n <= 64)
        return normalMultiply(A, B);

    int k = n / 2;

    Matrix A11(k, vector<long long>(k)), A12(k, vector<long long>(k)),
           A21(k, vector<long long>(k)), A22(k, vector<long long>(k));
    Matrix B11(k, vector<long long>(k)), B12(k, vector<long long>(k)),
           B21(k, vector<long long>(k)), B22(k, vector<long long>(k));

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];
            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    Matrix M1 = multiply(add(A11, A22), add(B11, B22));
    Matrix M2 = multiply(add(A21, A22), B11);
    Matrix M3 = multiply(A11, subtract(B12, B22));
    Matrix M4 = multiply(A22, subtract(B21, B11));
    Matrix M5 = multiply(add(A11, A12), B22);
    Matrix M6 = multiply(subtract(A21, A11), add(B11, B12));
    Matrix M7 = multiply(subtract(A12, A22), add(B21, B22));

    Matrix C11 = add(subtract(add(M1, M4), M5), M7);
    Matrix C12 = add(M3, M5);
    Matrix C21 = add(M2, M4);
    Matrix C22 = add(subtract(add(M1, M3), M2), M6);

    Matrix C(n, vector<long long>(n));
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }

    return C;
}

Matrix generateMatrix(int n) {
    Matrix A(n, vector<long long>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            A[i][j] = rand() % 10;
    return A;
}

int main() {
    srand(time(0));

    vector<int> sizes = {4, 16, 64, 512, 1024};

    cout << left << setw(20) << "Matrix Size"
         << right << setw(20) << "Time (microseconds)" << endl;
    cout << string(40, '-') << endl;

    for (int n : sizes) {
        Matrix A = generateMatrix(n);
        Matrix B = generateMatrix(n);

        auto start = high_resolution_clock::now();
        Matrix C = multiply(A, B);
        auto end = high_resolution_clock::now();

        cout << left << setw(20)
             << (to_string(n) + " x " + to_string(n))
             << right << setw(20)
             << duration_cast<microseconds>(end - start).count()
             << endl;
    }

    return 0;
}
