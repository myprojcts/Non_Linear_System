#include <iostream>
#include <cmath>

// Определение размера системы (например, 2 уравнения и 2 переменные)
const int n = 3;  // количество функций
const int m = 3;  // количество переменных

// Определение системы функций
double f1(double* vars) {
    return pow(vars[0], 2) + pow(vars[1], 2)+ vars[2] - 4;
}

double f2(double* vars) {
    return vars[0] - vars[1]+ vars[2] - 1;
}

double f3(double* vars){
    return vars[0] - vars[1] + vars[2] + 7;
}

// Производная функции f по переменной xi в точке x
double deriv(double (*f)(double*), double* x, int i, double h = 1e-5) {
    double x_plus_h[m];
    for (int j = 0; j < m; ++j) {
        x_plus_h[j] = x[j];
    }
    x_plus_h[i] += h;  // увеличиваем i-ую переменную на h
    return (f(x_plus_h) - f(x)) / h;
}

// Вычисление матрицы Якоби для системы функций в точке x
void jacobian(double (*functions[])(double*), double* x, double** J) {
    for (int i = 0; i < n; ++i) {        // перебор по функциям
        for (int j = 0; j < m; ++j) {    // перебор по переменным
            J[i][j] = deriv(functions[i], x, j);  // вычисляем производную f_i по x_j
        }
    }
}

// Вывод матрицы на экран
void print_matrix(double** J, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            std::cout << J[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int main() {
    // Массив функций
    double (*functions[n])(double*) = {f1, f2, f3};

    // Точка, в которой вычисляем матрицу Якоби
    double x[m] = {1, 1, 1};

    // Создаем матрицу Якоби
    double** J = new double*[n];
    for (int i = 0; i < n; ++i) {
        J[i] = new double[m];
    }

    // Вычисляем Якобиан
    jacobian(functions, x, J);

    // Вывод матрицы Якоби
    std::cout << "Jacobian matrix:\n";
    print_matrix(J, n, m);

    // Освобождаем память
    for (int i = 0; i < n; ++i) {
        delete[] J[i];
    }
    delete[] J;

    return 0;
}

