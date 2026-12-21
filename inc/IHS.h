#pragma once
#include <mh.h>
#include "cec2017.h"

// Improved HS
class IHS : public MH<double>
{
public:
    int    HMS  = 50;
    double HMCR = 0.95;

    // Parámetros de mejora (se recalculan en cada iteración según el progreso)
    double PAR_min = 0.10;   double PAR_max = 0.50;
    double bw_min  = 0.01;   double bw_max  = 5.0;

    IHS() {}
    IHS(int hms, double hmcr, double parmin, double parmax, double bwmin, double bwmax)
        : HMS(hms), HMCR(hmcr), PAR_min(parmin), PAR_max(parmax), bw_min(bwmin), bw_max(bwmax) {}

    ResultMH<double> optimize(Problem<double> &problem, int maxevals) override;
};