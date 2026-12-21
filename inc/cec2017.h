#pragma once

#include <problem.h>
#include <vector>
using namespace std;

// El benchmark está en C, hay que declararlo con enlazado C
extern "C" {
    #include "cec17.h"
}

/**
 * Envoltorio del benchmark CEC2017 como un Problem<double> de la plantilla.
 *
 * IMPORTANTE: CEC2017 es de MINIMIZACIÓN. El óptimo de la función f es f*100,
 * y el objetivo es acercar el fitness lo máximo posible a ese valor (error -> 0).
 * Por tanto, "mejor" significa fitness MÁS PEQUEÑO (al revés que en Portfolio).
 *
 * Cada llamada a fitness() invoca cec17_fitness(), que:
 *   - cuenta una evaluación,
 *   - guarda automáticamente los hitos (1%,2%,...,100% de evals) en
 *     results_<algname>/results_<funcid>_<dim>.txt (listo para tacolab).
 *
 * Por eso NO hay que llevar la cuenta de hitos a mano: el benchmark lo hace solo.
 */
class CEC2017 : public Problem<double>
{
private:
    int dim;                 // dimensión de la función (10, 30 o 50)
    const double lo = -100.0; // rango fijo del benchmark
    const double hi =  100.0;

public:
    CEC2017(int dimension) : dim(dimension) {}
    virtual ~CEC2017() {}

    // Evalúa la solución llamando al benchmark (una evaluación cada llamada)
    tFitness fitness(const tSolution<double> &solution) override
    {
        // cec17_fitness pide double*, hacemos una copia no-const
        vector<double> s(solution.begin(), solution.end());
        return cec17_fitness(&s[0]);
    }

    // Solución aleatoria uniforme en [-100, 100]^dim
    tSolution<double> createSolution() override
    {
        tSolution<double> sol(dim);
        for (int i = 0; i < dim; ++i)
            sol[i] = Random::get<double>(lo, hi);
        return sol;
    }

    size_t getSolutionSize() override { return dim; }

    pair<double, double> getSolutionDomainRange() override { return {lo, hi}; }

    // Una solución es válida si todas sus componentes están en [lo, hi]
    bool isValid(const tSolution<double> &solution) override
    {
        for (double x : solution)
            if (x < lo || x > hi) return false;
        return true;
    }

    // "Reparar" aquí es simplemente recortar (clip) a los límites del dominio
    void fix(tSolution<double> &solution) override
    {
        for (double &x : solution)
        {
            if (x < lo) x = lo;
            else if (x > hi) x = hi;
        }
    }
};
