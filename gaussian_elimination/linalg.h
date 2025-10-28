#ifndef LINALG.H
#define LINALG.H

#include <iostream>

class Linalg{
private:

    // переменные класса
    int n;
    int m;
    double* x;
    double** A;

    // демонстрация матрицы
    void show(double** A, int n, int m){
        for(int i = 0; i < n; ++i){
            for(int j = 0; j < m; ++j){
                std::cout<< A[i][j]<<" ";
            }
            std::cout<<"\n";
        }
        std::cout<<"\n";
    }
    // выделение нового одномерного массива
    double* new_vector(int n){
        double* v = new double[n];
        return v;
    }
    // выделение памяти под матрицу архитектурно - ориентированным способом кэш-локальность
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
    // копирование матрицы A_inp в матрицу A
    void matrix_copy(double** A_inp, double** A){
        for(int i = 0; i < this->n; ++i){
            for(int j = 0; j < this->n; ++j){
                A[i][j] = A_inp[i][j];
            }
        }
    }
    // копирование вектора x_inp в вектор x
    void vec_copy(double* x_inp, double* x){
        for(int i = 0; i < this->n; ++i){
            x[i] = x_inp[i];
        }
    }

    // дополнение матрицы системы до полной матрицы системы
    double** augmentation(double** A, double* v){
        this-> m = this->n+1;
        double** B = new_matrix_4(this->n, this->m);
        for(int i = 0; i < this->n; ++i){
            for(int j = 0; j < this->m; ++j){
                if(j == this->m-1){
                    B[i][j] = v[i];
                }
                else{
                    B[i][j] = A[i][j];
                }
            }
        }
        return B;
    }
    // операция обратной подстановки известных корней СЛАУ
    // для вычисления следующих корней
    double* backsub(double** U){
        double* ans = new double[n];
        ans[this->n-1] = U[this->n-1][this->m-1];

        for(int i = this->n-2; i >= 0; --i){
            double tmp_root = 0.0;
            for(int j = i+1; j < this->n; ++j){
                tmp_root += ans[j]*U[i][j];
            }
            ans[i] = U[i][this->m-1] - tmp_root;
        }
        return ans;
    }
    // разложение матрицы на верхнетреугольную по Гауссу
    void gaussian_elimination(double** A){
        double eps = 1e-12; // машинная точность
        for(int k = 0; k < this->n; ++k){
            double maxx = 0.0;
            int index = 0;
            for(int i = k; i < this->n; ++i){ // ищем максимум по модулю в столбце
                if(std::abs(A[i][k]) > maxx){
                    maxx = std::abs(A[i][k]);
                    index = i; // индекс максимума
                }
            }
            if(std::abs(maxx) < eps){
                continue; // если у нас в столбце одни нули то пропускаем его нахху шоб не делить на 0
            }
            if(k != index){
                std::swap(A[k], A[index]);
            }
            maxx = A[k][k]; // прикол чтобы мы не делили на абсолютное значение максимума иначе мы не получим строго 1 в нужном столбце
            for(int i = k; i < this->m; ++i){
                A[k][i] = A[k][i] / maxx; //
            }
            for(int j = k; j < n-1; ++j){
                double tmp = A[j+1][k];
                for(int i = k; i < this->m; ++i){
                    A[j+1][i] = A[j+1][i] + (A[k][i] * (-1.0*tmp));
                }
            }
        }
    }

public:
    // конструктор
    Linalg(double** A_inp, double* x_inp, int size){
        n = size;
        A = new_matrix_4(n, n);
        x = new_vector(n);
        m = n+1;

        matrix_copy(A_inp, A);
        vec_copy(x_inp, x);
    }

    double* solve(){
        double** A_ext = augmentation(A, x);
        gaussian_elimination(A_ext);
        double* solution = backsub(A_ext);
        show(A_ext, this->n, this->m);

        for(int i = 0; i < this->n; ++i){
            std::cout << solution[i] << " ";
        }
        std::cout << std::endl;

        delete[] A_ext;

        return solution;
    }
    // деструктор
    ~Linalg(){
        delete[] A;
        delete[] x;
    }
};

#endif // LINALG
