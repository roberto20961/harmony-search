#pragma once
#include <mh.h>
#include "cec2017.h"

class HSSW : public MH<double>
{
public:
    // Parámetros del HS (mismos que HS)
    int HMS  = 50;
    double HMCR = 0.95;
    double PAR  = 0.30;
    double bw   = 2.0;

    // Parámetros de la hibridación (ajustados sobre las 30 funciones en dim 10)
    int LS_freq  = 50; // cada cuántas armonías nuevas se lanza la BL
    int LS_evals = 50; // presupuesto de evaluaciones de cada ráfaga de BL

    HSSW() {}
    HSSW(int hms, double hmcr, double par, double bandwidth, int ls_freq, int ls_evals)
        : HMS(hms), HMCR(hmcr), PAR(par), bw(bandwidth), LS_freq(ls_freq), LS_evals(ls_evals) {}

    ResultMH<double> optimize(Problem<double> &problem, int maxevals) override;

private:
    // Búsqueda Local Solis-Wets
    void soliswets(Problem<double> &problem, tSolution<double> &sol, double &fit,
                   double delta, int ls_evals, int &evals, int maxevals);
};