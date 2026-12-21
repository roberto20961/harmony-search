#include "HS.h"
#include <algorithm>
using namespace std;

ResultMH<double> HS::optimize(Problem<double> &problem, int maxevals)
{
    int n = problem.getSolutionSize();
    double lo = problem.getSolutionDomainRange().first;
    double hi = problem.getSolutionDomainRange().second;

    int evals = 0;

    // Inicializamos la memoria armónica (HM) con HMS soluciones aleatorias
    vector<tSolution<double>> HM(HMS);
    vector<double> HM_fit(HMS);

    for (int i = 0; i < HMS; ++i)
    {
        HM[i] = problem.createSolution();
        HM_fit[i] = problem.fitness(HM[i]);
        evals++;
    }

    // Bucle principal: improvisar una armonía nueva en cada iteración
    while (evals < maxevals)
    {
        tSolution<double> new_h(n);

        for (int d = 0; d < n; ++d)
        {
            if (Random::get<double>(0.0, 1.0) < HMCR)
            {
                int k = Random::get<int>(0, HMS - 1); // Músico aleatorio de la memoria
                new_h[d] = HM[k][d];

                if (Random::get<double>(0.0, 1.0) < PAR)
                    new_h[d] += Random::get<double>(-1.0, 1.0) * bw;
            }
            else
            {
                new_h[d] = Random::get<double>(lo, hi);
            }
        }

        problem.fix(new_h);
        double new_fit = problem.fitness(new_h);
        evals++;

        // Si mejora a la PEOR armonía (mayor fitness, porque MINIMIZAMOS), la sustituye
        int worst = max_element(HM_fit.begin(), HM_fit.end()) - HM_fit.begin();

        if (new_fit < HM_fit[worst])
        {
            HM[worst] = new_h;
            HM_fit[worst] = new_fit;
        }
    }

    // Devolver la mejor armonía de la memoria
    int best = min_element(HM_fit.begin(), HM_fit.end()) - HM_fit.begin();
    return ResultMH<double>(HM[best], HM_fit[best], evals);
}