#ifndef GNUPLOT_H
#define GNUPLOT_H

#include <iostream>
#include <string>
#include <stdio.h>
#include <stdlib.h>

class gnuplot {
public:
    gnuplot();
    ~gnuplot();
    void operator () (const std::string& command);
protected:
    FILE* gnuplotpipe;
};

gnuplot::gnuplot(){
    gnuplotpipe = _popen("gnuplot -persist", "w");
    if(!gnuplotpipe){
        std::cerr<<("Gnuplot not found!");
    }
}

gnuplot::~gnuplot(){
    fprintf(gnuplotpipe, "exit\n");
    _pclose(gnuplotpipe);
}

void gnuplot::operator() (const std::string& command){
    fprintf(gnuplotpipe, "%s\n", command.c_str());
    fflush(gnuplotpipe);
}

#endif // GNUPLOT_H
