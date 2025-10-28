#ifndef JACOBIAN.H
#define JACOBIAN.H

#include <iostream>
#include <cmath>

typedef double (*functype)(double*);

class Jacobian{
private:

    // входные данные
    int n; // размер вектора указателей на функции
    double* initial; // вектор входных значений {x1, x2, ..., xn}
    functype* functions; // вектор указателей на функции

    double** J;

    // демонстрация матрицы
    void show(double** A, int n, int m){
        for(int i = 0; i < n; ++i){
            for(int j = 0; j < m; ++j){
                std::cout<< A[i][j]<<" ";
            }
            std::cout<<"\n";
        }
        //std::cout<<"\n";
    }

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

    double deriv_4(double(*f)(double*), double* x, int i){
        // величина шага получена из уравнения h^4 + eps/h = 0
        const double h = 0.00063096;
        double* x_plus_h_1 = new double[n];
        double* x_minus_h_1 = new double[n];
        double* x_plus_h_2 = new double[n];
        double* x_minus_h_2 = new double[n];
        for(int j = 0; j < this->n; ++j){
            x_plus_h_1[j] = x[j];
            x_minus_h_1[j] = x[j];

            x_plus_h_2[j] = x[j];
            x_minus_h_2[j] = x[j];
        }
        x_plus_h_1[i] += h;
        x_minus_h_1[i] -= h;
        x_plus_h_2[i] += 2.0*h;
        x_minus_h_2[i] -= 2.0*h;

        // аппроксимация производной средней конечной разностью с порядком O(h^4)
        double part_deriv = ((f(x_minus_h_2) - 8.0*f(x_minus_h_1)) + (8.0*f(x_plus_h_1) - f(x_plus_h_2)))/(12.0*h);

        delete[] x_plus_h_1;
        delete[] x_minus_h_1;
        delete[] x_plus_h_2;
        delete[] x_minus_h_2;

        return part_deriv;
    }

    double deriv(double(*f)(double*), double* x, int i){
        const double h = 46e-7;
        double* x_plus_h = new double[n];
        double* x_minus_h = new double[n];

        for(int j = 0; j < this->n; ++j){
            x_plus_h[j] = x[j];
            x_minus_h[j] = x[j];
        }
        x_plus_h[i] += h;
        x_minus_h[i] -= h;

        double part_deriv = (f(x_plus_h) - f(x_minus_h))/(2.0*h);

        delete[] x_plus_h;
        delete[] x_minus_h;

        return part_deriv;
    }

public:

    Jacobian(int size, double* input_value_vec, functype* funcs){
        this->n = size;
        this->initial = input_value_vec;
        this->functions = funcs;
        this->J = new_matrix_4(n,n); // обработать случай n = 0
        }

    double** calculate(){
        //double** J = new_matrix_4(n, n);
        //this->J = new_matrix_4(n, n);
        //     +-----------------+
        //     | df1/dx1 df1/dx2 |
        // j = |                 |
        //     | df2/dx1 df2/dx2 |
        //     +-----------------+

        for(int i = 0; i < n; ++i){
            for(int j = 0; j < n; ++j){
                this->J[i][j] = deriv_4(functions[i], initial, j);
            }
        }
        show(this->J,n,n);
        return this->J;
    }

    ~Jacobian(){
        delete[] this->J;
    }
};

#endif // jacobian
