#include <iostream>
#include <cmath>
#include <cassert>

const double eps = 1e-11;

// ТЕСТ 1 Определяем тестовые функции
double f1(double* x) {
    return x[0] * x[0] + x[1] * x[1] - 4; // x^2 + y^2 - 4 = 0
}

double f2(double* x) {
    return x[0] - x[1] - 1; // x - y - 1 = 0
}

void test_1(){
    const int n = 2; // Две функции и две переменные

    double x[n] = {1.0, 1.0}; // Начальные значения x = 1, y = 1

    functype* functions = new functype[n]; // Массив указателей на функции

    functions[0] = &f1; // Уравнение 1: x^2 + y^2 - 4 = 0
    functions[1] = &f2; // Уравнение 2: x - y - 1 = 0

    Jacobian jacobian(n, x, functions); // Создаем объект Якобиана
    double** J = jacobian.calculate(); // Вычисляем матрицу Якобиана

    // Проверяем значения Якобиана (значения частных производных)
    // Ожидаемый Якобиан для f1 и f2 в точке (1, 1):
    // | 2x    2y |
    // | 1     -1 |
    assert(fabs(J[0][0] - 2.0) < eps); // df1/dx = 2
    assert(fabs(J[0][1] - 2.0) < eps); // df1/dy = 2
    assert(fabs(J[1][0] - 1.0) < eps); // df2/dx = 1
    assert(fabs(J[1][1] + 1.0) < eps); // df2/dy = -1

    std::cout << "Test 1 passed!" << std::endl;

    // Освобождаем память
    delete[] functions;
}


// ТЕСТ 2 Определяем тестовые функции
double f3(double* x) {
    return x[0] * x[0] + x[1] * x[1] - 4; // x^2 + y^2 - 4 = 0
}

double f4(double* x) {
    return x[0] - x[1] - 1; // x - y - 1 = 0
}

double f5(double* x) {
    return x[0] * x[1] - 1; // x * y - 1 = 0
}

void test_2(){
    const int n = 3; // Три функции и три переменные

    double x[n] = {1.0, 1.0, 1.0}; // Начальные значения x = 1, y = 1, z = 1

    functype* functions = new functype[n]; // Массив указателей на функции

    functions[0] = &f3; // Уравнение 1: x^2 + y^2 - 4 = 0
    functions[1] = &f4; // Уравнение 2: x - y - 1 = 0
    functions[2] = &f5; // Уравнение 3: x * y - 1 = 0

    Jacobian jacobian(n, x, functions); // Создаем объект Якобиана
    double** J = jacobian.calculate(); // Вычисляем матрицу Якобиана

    // Ожидаемый Якобиан для f1, f2, f3 в точке (1, 1, 1):
    // | 2x    2y     0 |
    // | 1     -1     0 |
    // | y     x      0 |

    assert(fabs(J[0][0] - 2.0) < eps); // df1/dx = 2
    assert(fabs(J[0][1] - 2.0) < eps); // df1/dy = 2
    assert(fabs(J[0][2]) < eps);       // df1/dz = 0

    assert(fabs(J[1][0] - 1.0) < eps); // df2/dx = 1
    assert(fabs(J[1][1] + 1.0) < eps); // df2/dy = -1
    assert(fabs(J[1][2]) < eps);       // df2/dz = 0

    assert(fabs(J[2][0] - 1.0) < eps); // df3/dx = y = 1
    assert(fabs(J[2][1] - 1.0) < eps); // df3/dy = x = 1
    assert(fabs(J[2][2]) < eps);       // df3/dz = 0

    std::cout << "Test 2 passed!" << std::endl;

    // Освобождаем память
    delete[] functions;
}


// Определяем более сложные функции
double f6(double* x) {
    return sin(x[0]) + cos(x[1]) - 2;
}

double f7(double* x) {
    return exp(x[0]) - x[1] * x[1];
}

void test_3() {
    const int n = 2; // Две функции и две переменные

    double x[n] = {1.0, 1.0}; // Начальные значения

    functype* functions = new functype[n];

    functions[0] = &f6; // Уравнение 1: sin(x) + cos(y) - 2
    functions[1] = &f7; // Уравнение 2: exp(x) - y^2

    Jacobian jacobian(n, x, functions);
    double** J = jacobian.calculate();

    // Ожидаемый Якобиан для f1 и f2 в точке (1, 1):
    // | cos(x)    -sin(y) |
    // | exp(x)    -2y     |

    assert(fabs(J[0][0] - cos(1.0)) < eps); // df1/dx = cos(1)
    assert(fabs(J[0][1] + sin(1.0)) < eps); // df1/dy = -sin(1)

    assert(fabs(J[1][0] - exp(1.0)) < eps); // df2/dx = exp(1)
    assert(fabs(J[1][1] + 2.0 * 1.0) < eps); // df2/dy = -2y

    std::cout << "Test 3 passed!" << std::endl;

    delete[] functions;

}

// Определяем тестовые функции
double f8(double* x) {
    return x[0] * x[0] - x[1]; // x^2 - y = 0
}

double f9(double* x) {
    return x[0] - x[1] * x[1]; // x - y^2 = 0
}

void test_4() {
    const int n = 2; // Две функции и две переменные

    double x[n] = {0.0, 0.0}; // Начальные значения (оба равны нулю)

    functype* functions = new functype[n];

    functions[0] = &f8; // Уравнение 1: x^2 - y = 0
    functions[1] = &f9; // Уравнение 2: x - y^2 = 0

    Jacobian jacobian(n, x, functions);
    double** J = jacobian.calculate();

    // Ожидаемый Якобиан для f1 и f2 в точке (0, 0):
    // | 2x    -1 |
    // | 1     -2y|

    assert(fabs(J[0][0] - 0.0) < eps); // df1/dx = 2*0 = 0
    assert(fabs(J[0][1] - (-1.0)) < eps); // df1/dy = -1

    assert(fabs(J[1][0] - 1.0) < eps); // df2/dx = 1
    assert(fabs(J[1][1] - 0.0) < eps); // df2/dy = -2*0 = 0

    std::cout << "Test 4 (boundary conditions) passed!" << std::endl;

    // Освобождаем память
    delete[] functions;

}

// Определяем тестовые функции
double f10(double* x) {
    return cos(x[0]) - exp(x[1]); // cos(x) - exp(y) = 0
}

double f11(double* x) {
    return log(x[0]) - sin(x[1]); // log(x) - sin(y) = 0
}

void test_5() {
    const int n = 2; // Две функции и две переменные

    double x[n] = {2.0, 1.0}; // Начальные значения

    functype* functions = new functype[n];

    functions[0] = &f10; // Уравнение 1: cos(x) - exp(y) = 0
    functions[1] = &f11; // Уравнение 2: log(x) - sin(y) = 0

    Jacobian jacobian(n, x, functions);
    double** J = jacobian.calculate();

    // Ожидаемый Якобиан для f1 и f2 в точке (2, 1):
    // | -sin(x)    -exp(y)  |
    // | 1/x        -cos(y)  |

    assert(fabs(J[0][0] - (-sin(2.0))) < eps); // df1/dx = -sin(2)
    assert(fabs(J[0][1] - (-exp(1.0))) < eps); // df1/dy = -exp(1)

    assert(fabs(J[1][0] - (1.0 / 2.0)) < eps); // df2/dx = 1/x
    assert(fabs(J[1][1] - (-cos(1.0))) < eps); // df2/dy = -cos(1)

    std::cout << "Test 5 (trig and exp) passed!" << std::endl;

    // Освобождаем память
    delete[] functions;
}

// Определяем тестовые функции
double f12(double* x) {
    return x[0] * x[1] * x[2]; // f1 = x*y*z
}

double f13(double* x) {
    return x[0] * x[0] + x[1] * x[2]; // f2 = x^2 + y*z
}

double f14(double* x) {
    return x[0] + x[1] - x[2]; // f3 = x + y - z
}

void test_6() {
    const int n = 3; // Три функции и три переменные

    double x[n] = {1.0, 2.0, 3.0}; // Начальные значения

    functype* functions = new functype[n];

    functions[0] = &f12; // Уравнение 1: x*y*z
    functions[1] = &f13; // Уравнение 2: x^2 + y*z
    functions[2] = &f14; // Уравнение 3: x + y - z

    Jacobian jacobian(n, x, functions);
    double** J = jacobian.calculate();

    // Ожидаемый Якобиан для f1, f2 и f3 в точке (1, 2, 3):
    // | y*z     x*z    x*y  |
    // | 2x      z      y    |
    // | 1       1      -1   |

    assert(fabs(J[0][0] - (2.0 * 3.0)) < eps); // df1/dx = y*z = 2*3
    assert(fabs(J[0][1] - (1.0 * 3.0)) < eps); // df1/dy = x*z = 1*3
    assert(fabs(J[0][2] - (1.0 * 2.0)) < eps); // df1/dz = x*y = 1*2

    assert(fabs(J[1][0] - (2.0 * 1.0)) < eps); // df2/dx = 2*x = 2*1
    assert(fabs(J[1][1] - 3.0) < eps);         // df2/dy = z = 3
    assert(fabs(J[1][2] - 2.0) < eps);         // df2/dz = y = 2

    assert(fabs(J[2][0] - 1.0) < eps);         // df3/dx = 1
    assert(fabs(J[2][1] - 1.0) < eps);         // df3/dy = 1
    assert(fabs(J[2][2] + 1.0) < eps);         // df3/dz = -1

    std::cout << "Test 6 (multiple variables) passed!" << std::endl;

    // Освобождаем память

    delete[] functions;
}

double f15(double* x){
    return pow(x[0],3) - pow(x[1],2) - 4;
}
double f16(double* x){
    return x[0]*pow(x[1],3) - x[1] - 14;
}

void test_7() {
    const int n = 2; // Три функции и три переменные

    double x[n] = {3.0, 2.0}; // Начальные значения

    functype* functions = new functype[n];

    functions[0] = &f15; // Уравнение 1: x*y*z
    functions[1] = &f16; // Уравнение 2: x^2 + y*z

    Jacobian jacobian(n, x, functions);
    double** J = jacobian.calculate();

    // Ожидаемый Якобиан для f1, f2 и f3 в точке (1, 2, 3):
    // | y*z     x*z    x*y  |
    // | 2x      z      y    |
    // | 1       1      -1   |

    assert(fabs(J[0][0] - (3.0*pow(x[0],2))) < eps); // df1/dx = y*z = 2*3
    assert(fabs(J[0][1] - ((-2.0*x[1])) < eps)); // df1/dy = x*z = 1*3

    assert(fabs(J[1][0] - (pow(x[1],3))) < eps); // df2/dx = 2*x = 2*1
    assert(fabs(J[1][1] - (3.0*x[0]*pow(x[1],2)-1) < eps));         // df2/dy = z = 3

    std::cout << "Test 7 passed!" << std::endl;

    // Освобождаем память

    delete[] functions;
}
