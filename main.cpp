#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <sys/stat.h>
#include <random.hpp>

#include "cec2017.h"
#include "randomsearch.h"
#include "HS.h"
#include "HSSW.h"
#include "IHS.h"

using namespace std;
using Random = effolkronium::random_static;

// Crea el directorio results_<algname> si no existe
void ensure_results_dir(const string &algname)
{
    string dir = "results_" + algname;
    mkdir(dir.c_str(), 0777);
}

unique_ptr<MH<double>> make_algorithm(const string &name)
{
    if (name == "hs")     return make_unique<HS>();
    if (name == "hssw")   return make_unique<HSSW>();
    if (name == "ihs")    return make_unique<IHS>();
    if (name == "random") return make_unique<RandomSearch>();
    return nullptr;
}


// Lanza un algoritmo sobre TODO el benchmark CEC2017. Uso: ./main <algname> <dim> (pej ./main hs 10)
int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cerr << "Uso: " << argv[0] << " <algname> <dim>\n";
        cerr << "   algname: random | hs | hssw | ihs\n";
        cerr << "   dim    : 10, 30 o 50\n";
        return 1;
    }

    string algname = argv[1];
    int dim = stoi(argv[2]);

    if (make_algorithm(algname) == nullptr)
    {
        cerr << "Algoritmo desconocido: " << algname << "\n";
        return 1;
    }

    // 10 semillas aleatorias
    vector<long> seeds = {42, 777, 2026, 20, 2005, 4403, 1992, 7654, 2341, 1109};

    ensure_results_dir(algname);

    int max_evals = 10000 * dim;

    CEC2017 problem(dim);

    for (int funcid = 1; funcid <= 30; ++funcid)
    {
        for (long seed : seeds)
        {
            cec17_init(algname.c_str(), funcid, dim);
            Random::seed(seed);

            auto alg = make_algorithm(algname);
            ResultMH<double> res = alg->optimize(problem, max_evals);

            cout << "alg=" << algname << " F" << funcid << " dim=" << dim
                 << " seed=" << seed
                 << " error=" << cec17_error(res.fitness) << "\n";
        }
    }

    cout << "\nHecho. Ficheros de hitos en results_" << algname << "/\n";
    cout << "Para analizarlos:  python3 analyze.py --collect\n";
    return 0;
}