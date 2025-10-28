#include <iostream>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>
#include "C:\Users\Владислав\Desktop\muctr_tasks\snlu\gplot\gnuplot.h"

int main(){
    gnuplot p;
    p("set term postscript eps");
    p("set output \"a.eps\" ");
    p("plot \'./a.dat\' u 1:2 w l");
    return 0;
}
