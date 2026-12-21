#pragma once
#include <mh.h>
#include "cec2017.h"

// Búsqueda aleatoria pura: genera soluciones al azar y se queda con la mejor.
class RandomSearch : public MH<double>
{
public:
    ResultMH<double> optimize(Problem<double> &problem, int maxevals) override
    {
        tSolution<double> best_sol = problem.createSolution();
        double best_fit = problem.fitness(best_sol);
        int evals = 1;

        while (evals < maxevals)
        {
            tSolution<double> sol = problem.createSolution();
            double fit = problem.fitness(sol);
            evals++;

            if (fit < best_fit)
            {
                best_sol = sol;
                best_fit = fit;
            }
        }
        return ResultMH<double>(best_sol, best_fit, evals);
    }
};
