#include "IHS.h"
#include <algorithm>
#include <cmath>
using namespace std;

ResultMH<double> IHS::optimize(Problem<double> &problem, int maxevals)
{
    int n = problem.getSolutionSize();
    double lo = problem.getSolutionDomainRange().first;
    double hi = problem.getSolutionDomainRange().second;

    int evals = 0;

    // Inicializar la memoria armónica (igual que HS)
    vector<tSolution<double>> HM(HMS);
    vector<double> HM_fit(HMS);
    for (int i = 0; i < HMS; ++i)
    {
        HM[i] = problem.createSolution();
        HM_fit[i] = problem.fitness(HM[i]);
        evals++;
    }

    // Constante de la caída exponencial de bw: bw(ratio) = bw_max * exp(c * ratio)
    double c = log(bw_min / bw_max);

    while (evals < maxevals)
    {
        // Novedad respecto a HS: PAR y bw adaptativos según el progreso
        double ratio = (double)evals / maxevals; // 0 al inicio, 1 al final
        double PAR = PAR_min + (PAR_max - PAR_min) * ratio; // crece de min a max
        double bw  = bw_max * exp(c * ratio); // decrece de max a min

        // Improvisar una nueva armonía aleatoria
        tSolution<double> new_h(n);
        for (int d = 0; d < n; ++d)
        {
            if (Random::get<double>(0.0, 1.0) < HMCR)
            {
                int k = Random::get<int>(0, HMS - 1);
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

        // Sustituir la peor si mejora
        int worst = max_element(HM_fit.begin(), HM_fit.end()) - HM_fit.begin();
        if (new_fit < HM_fit[worst])
        {
            HM[worst] = new_h;
            HM_fit[worst] = new_fit;
        }
    }

    int best = min_element(HM_fit.begin(), HM_fit.end()) - HM_fit.begin();
    return ResultMH<double>(HM[best], HM_fit[best], evals);
}