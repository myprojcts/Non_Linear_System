#ifndef TESTS.H
#define TESTS.H

#include <cassert>
#include <cmath>

const double eps = 1e-12;

double** new_matrix_4(int n, int m){
    double** A = new double*[n*sizeof(double*)+n*m*sizeof(double)];
    if(A == nullptr){
        return nullptr;
    }
    A[0] = (double*)(A + n);
    for(int i = 1; i < n; ++i){
        A[i] = A[i - 1] + m;
    }
    return A;
}

void slau_test_1(){
    int n = 3;
    double A_tmp[n][n] = {{10, -5, -3},
                          {6, 4, -5},
                          {3, -4, -6}};
    double x_tmp[n] = {-9, -1, -23};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    assert(fabs(solution[0] - 1.0) < eps); // x0 = 1
    assert(fabs(solution[1] - 2.0) < eps); // x1 = 2
    assert(fabs(solution[2] - 3.0) < eps); // x2= 3

    std::cout << "Test 1 passed!" << std::endl;

    delete[] solution;
}


void slau_test_2(){
    int n = 2;
    double A_tmp[n][n] = {{4, 3},
                          {3, 7}};
    double x_tmp[n] = {11, 13};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    assert(fabs(solution[0] - 2.0) < eps); // x0 = 2
    assert(fabs(solution[1] - 1.0) < eps); // x1 = 1
    std::cout << "Test 2 passed!" << std::endl;

    delete[] solution;
}

void slau_test_3(){
    int n = 3;
    double A_tmp[n][n] = {{0.5, 1.5, 2.5},
                          {1.1, 0.9, 1.2},
                          {3.2, 2.1, 0.8}};
    double x_tmp[n] = {4.8, 3.1, 5.9};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    assert(fabs(solution[0] - (28.0/47.0)) < eps); // x0 = 1
    assert(fabs(solution[1] - (1111.0/705.0)) < eps); // x1 = 2
    assert(fabs(solution[2] - (201.0/235.0)) < eps); // x2 = 1

    std::cout << "Test 3 passed!" << std::endl;

    delete[] solution;
}

void slau_test_4(){
    int n = 3;
    double A_tmp[n][n] = {{1, -1, 2},
                          {2, -2, 4},
                          {3, 1, -1}};
    double x_tmp[n] = {4, 8, 3};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    // ќжидаем результат с неопределенностью
    assert(fabs(solution[0] - 1.75) < eps); // x0 = 1.75
    assert(fabs(solution[1] - (-2.25)) < eps); // x1 = -2.25
    assert(fabs(solution[2] - 0.0) < eps); // x2 = 0

    std::cout << "Test 4 passed!" << std::endl;

    delete[] solution;
}

void slau_test_5(){
    int n = 4;
    double A_tmp[n][n] = {{2, 5, 4, 1},
                          {1, 3, 2, 1},
                          {2, 10, 9, 7},
                          {3, 8, 9, 2},};
    double x_tmp[n] = {20, 11, 40, 37};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    assert(fabs(solution[0] - 1.0) < eps); // x0 = 1
    assert(fabs(solution[1] - 2.0) < eps); // x1 = 2
    assert(fabs(solution[2] - 2.0) < eps); // x2 = 3
    assert(fabs(solution[3] - 0.0) < eps); // x3 = 4

    std::cout << "Test 5 passed!" << std::endl;

    delete[] solution;
}

void slau_test_6(){
    int n = 3;
    double A_tmp[n][n] = {{1, -1, 1},
                          {1, -2, 1},
                          {1, -4, -2}};
    double x_tmp[n] = {6, 9, 3};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    assert(fabs(solution[0] - (-1.0)) < eps); // x0 = 1
    assert(fabs(solution[1] - (-3.0)) < eps); // x1 = 2
    assert(fabs(solution[2] - (4.0)) < eps); // x2 = 3

    std::cout << "Test 6 passed!" << std::endl;

    delete[] solution;
}

void slau_test_7(){
    int n = 3;
    double A_tmp[n][n] = {{3, 1, 3},
                          {5, -2, 2},
                          {2, 2, 3}};
    double x_tmp[n] = {2, 1, 1};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    assert(fabs(solution[0] - (-9.0)) < eps); // x0 = 1
    assert(fabs(solution[1] - (-10.0)) < eps); // x1 = 2
    assert(fabs(solution[2] - 13.0) < eps); // x2 = 3

    std::cout << "Test 7 passed!" << std::endl;

    delete[] solution;
}

void slau_test_8(){
    int n = 3;
    double A_tmp[n][n] = {{1, -1, 1},
                          {1, -2, 1},
                          {1, -4, -2}};
    double x_tmp[n] = {6, 9, 3};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    assert(fabs(solution[0] - (-1.0)) < eps); // x0 = 1
    assert(fabs(solution[1] - (-3.0)) < eps); // x1 = 2
    assert(fabs(solution[2] - (4.0)) < eps); // x2 = 3

    std::cout << "Test 8 passed!" << std::endl;

    delete[] solution;
}
/*
void slau_test_9(){
    int n = 4;
    double A_tmp[n][n] = {{3, 1, -1, 1},
                          {1, 3, 1, -1},
                          {-1, 1, 3, 1},
                          {1, -1, 1, 3},};
    double x_tmp[n] = {0, 0, 0, 0};

    double** A = new_matrix_4(n, n);
    double* x = new double[n];

    for(int i = 0; i < n; ++i){
        x[i] = x_tmp[i];
        for(int j = 0; j < n; ++j){
            A[i][j] = A_tmp[i][j];
        }
    }
    Linalg solver(A, x, n);
    double* solution = solver.solve();

    assert(fabs(solution[0] - 1.0) < eps); // x0 = 1
    assert(fabs(solution[1] - (-1.0)) < eps); // x1 = 2
    assert(fabs(solution[2] - 1.0) < eps); // x2 = 3
    assert(fabs(solution[3] - (-1.0)) < eps); // x3 = 4

    std::cout << "Test 9 passed!" << std::endl;

    delete[] solution;
}
*/
#endif // TESTS
