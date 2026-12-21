#include "HSSW.h"
#include <algorithm> 
using namespace std;

ResultMH<double> HSSW::optimize(Problem<double> &problem, int maxevals)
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

    int contador_ls = 0; // Contador de armonías nuevas desde la última BL

    while (evals < maxevals)
    {
        // Creamos una armonía nueva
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

        // Búsqueda local periódica sobre una armonía ALEATORIA de la memoria
        contador_ls++;
        if (contador_ls >= LS_freq && evals < maxevals)
        {
            contador_ls = 0;
            int idx = Random::get<int>(0, HMS - 1);
            soliswets(problem, HM[idx], HM_fit[idx], 0.2, LS_evals, evals, maxevals);
        }
    }

    int best = min_element(HM_fit.begin(), HM_fit.end()) - HM_fit.begin();
    return ResultMH<double>(HM[best], HM_fit[best], evals);
}

// Búsqueda local Solis-Wets (versión del repo del profe, como método de HSSW)

void HSSW::soliswets(Problem<double> &problem, tSolution<double> &sol, double &fit,
                     double delta, int ls_evals, int &evals, int maxevals)
{
    int n = problem.getSolutionSize();

    vector<double> bias(n, 0.0), dif(n), newsol(n);
    int local = 0, num_success = 0, num_failed = 0;

    while (local < ls_evals && evals < maxevals)
    {
        // Movimiento tentativo: sol + bias + dif  (dif aleatorio positivo)
        for (int i = 0; i < n; ++i)
        {
            dif[i]    = Random::get<double>(0.0, delta);
            newsol[i] = sol[i] + bias[i] + dif[i];
        }
        problem.fix(newsol);
        double newfit = problem.fitness(newsol);
        evals++; local++;

        if (newfit < fit)
        {
            sol = newsol; fit = newfit;
            for (int i = 0; i < n; ++i) bias[i] = 0.2 * bias[i] + 0.4 * (dif[i] + bias[i]);
            num_success++; num_failed = 0;
        }
        else if (local < ls_evals && evals < maxevals)
        {
            // Probar el movimiento OPUESTO: sol - bias - dif
            for (int i = 0; i < n; ++i) newsol[i] = sol[i] - bias[i] - dif[i];
            problem.fix(newsol);
            newfit = problem.fitness(newsol);
            evals++; local++;

            if (newfit < fit)
            {
                sol = newsol; fit = newfit;
                for (int i = 0; i < n; ++i) bias[i] = bias[i] - 0.4 * (dif[i] + bias[i]);
                num_success++; num_failed = 0;
            }
            else
            {
                for (int i = 0; i < n; ++i) bias[i] /= 2.0;
                num_success = 0; num_failed++;
            }
        }

        // Autoajuste del paso
        if (num_success >= 5) { num_success = 0; delta *= 2.0; }
        else if (num_failed >= 3) { num_failed = 0; delta /= 2.0; }
    }
}