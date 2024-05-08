#include "goldbach.hpp"
#include <iostream>
#include <cmath>
#include <sstream>
#include <iostream>
#include <string>


// funcion auxliar que verifica si es un numero pr
bool isPrime(long long num) {
  if (num <= 1) return false;
  if (num <= 3) return true;
  if (num % 2 == 0 || num % 3 == 0) return false;
  for (long long i = 5; i * i <= num; i += 6) {
    if (num % i == 0 || num % (i + 2) == 0)
      return false;
  }
  return true;
}

// Calcula he imprime las sumas de goldbach
void calculateAndPrintSums(long long number) {
  bool isNegative = number < 0;
  number = std::abs(number);

  if (number < 6) {
    std::cout << number << ": NA" << std::endl;
    return;
  }

  int count = 0;
  std::ostringstream sums;

  if (number % 2 == 0) { // numeros pares
    for (long long i = 2; i <= number / 2; ++i) {
      if (isPrime(i) && isPrime(number - i)) {
        if (isNegative) {
          sums << i << " + " << (number - i) << ", ";
        }
        count++;
      }
    }
  } else { // numeros impares
    for (long long i = 2; i <= number; ++i) {
      for (long long j = i; j <= number; ++j) {
        long long k = number - i - j;
        if (k >= j && isPrime(i) && isPrime(j) && isPrime(k)) {
          if (isNegative) {
            sums << i << " + " << j << " + " << k << ", ";
          }
          count++;
        }
      }
    }
  }

  if (isNegative) {
    std::cout << -number << ": " << count << " sums: " 
    << sums.str().substr(0, sums.str().length() - 2) << std::endl;
  } else {
    std::cout << number << ": " << count << " sums" << std::endl;
  }
}

// metodo que lee la entrada de numeros para llamar a metodo que realiza sumas
void processInput(){
  std::string line;
  int totalNumbers = 0;

  while (std::getline(std::cin, line)) {
    try {
      long long number = std::stoll(line);
      calculateAndPrintSums(number);
      totalNumbers++;
    } catch (const std::invalid_argument& ia) {
      std::cerr << "invalid input" << std::endl;
    } catch (const std::out_of_range& oor) {
      std::cout << "NA" << std::endl;
    }
  }

  std::cout << "Total: " << totalNumbers << " numbers" << std::endl;
}