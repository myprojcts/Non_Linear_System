#include <iostream>
#include <cmath>
#include "C:\Users\Владислав\Desktop\muctr_tasks\snlu\tests\jacobian.h"

// определяем функции
double f1(double* x){
    return pow(x[0],2) + pow(x[1],2) - 4;
}

double f2(double* x){
    return x[0] - x[1] - 1;
}


int main(){
    const int n = 2;
    double x[n] = {2, 4};

    functype* functions = new functype[n];
    functions[0] = &f1;
    functions[1] = &f2;

    Jacobian j(n, x, functions);
    double** g = j.calculate();
    g = nullptr;
    delete[] functions;
    return 0;
}
