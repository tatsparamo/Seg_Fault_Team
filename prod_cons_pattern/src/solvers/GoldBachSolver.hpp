#ifndef GOLDBACHSOLVER_H
#define GOLDBACHSOLVER_H

#include <vector>
#include <cstdint>

class GoldBachSolver {

	protected:
		// vector de resultados
		std::vector<std::vector<int64_t>> resultVector;
	public:
		GoldBachSolver();
		~GoldBachSolver();
		// Declaraciones de las funciones
		bool isPrime(int64_t num);
		std::vector<std::vector<int64_t>> calculateSums(std::vector<int64_t> numbers);
};

#endif // GOLDBACHSOLVER_H