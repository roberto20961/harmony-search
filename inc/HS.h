#pragma once
#include <mh.h>
#include "cec2017.h"

class HS : public MH<double>
{
public:
    int HMS  = 50; // Harmony Memory Size (nº de soluciones en memoria)
    double HMCR = 0.95; // Harmony Memory Considering Rate (prob. de usar memoria)
    double PAR = 0.30; // Pitch Adjustment Rate (prob. de afinar la nota)
    double bw = 2.0; // Bandwidth (amplitud del ajuste; rango total = 200)

    HS() {}
    HS(int hms, double hmcr, double par, double bandwidth) : HMS(hms), HMCR(hmcr), PAR(par), bw(bandwidth) {}

    ResultMH<double> optimize(Problem<double> &problem, int maxevals) override;
};
