#pragma once
#include <vector>
/**
 * Typedef for the fitness function return type.
 *
 * This is an example, change it for your specific problem.
 *
 */
typedef double tFitness;   // CEC2017: los errores van de 1e-8 a 1e+17, float NO vale (pierde precisión)

/**
 * Domain of each element
 */
template<typename tDomain>
using tSolution = std::vector<tDomain>;

/**
 * Represent the new option to select the heuristic
 */
typedef tFitness tHeuristic;
