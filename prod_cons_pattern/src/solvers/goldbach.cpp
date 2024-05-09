#include "goldbach.hpp"
#include <iostream>
#include <cmath>
#include <sstream>
#include <iostream>

bool isPrime(long long num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (long long i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

std::string calculateAndPrintSums(long long number) {
  bool isNegative = number < 0;
  number = std::abs(number);
  std::ostringstream sums;
  int count = 0;

  if (number < 6) {
    return std::to_string(isNegative ? -number : number) + ": NA";
  }

  if (number % 2 == 0) {
    for (long long i = 2; i <= number / 2; ++i) {
      if (isPrime(i) && isPrime(number - i)) {
        if (count > 0) sums << ", ";
        sums << i << " + " << (number - i);
        count++;
      }
    }
  } else {
    for (long long i = 2; i <= number; ++i) {
      for (long long j = i; j <= number; ++j) {
        long long k = number - i - j;
        if (k >= j && isPrime(i) && isPrime(j) && isPrime(k)) {
          if (count > 0) sums << ", ";
          sums << i << " + " << j << " + " << k;
          count++;
        }
      }
    }
  }

  std::string result = sums.str();
  return std::to_string(isNegative ? -number : number) + ": " + std::to_string(count) + " sums" + (isNegative ? ": " + result : "");
}