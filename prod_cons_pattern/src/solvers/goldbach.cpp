#include "goldbach.hpp"
#include <iostream>
#include <cmath>
#include <sstream>
#include <vector>

goldbach::goldbach(){}
goldbach::~goldbach(){}

bool goldbach::isPrime(long long num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (long long i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

std::vector<std::vector<int>> goldbach::calculateAndPrintSums(std::vector<int> numbers) {
  int size = numbers.size();
  int number = 0;
  std::vector<int> tempVector = {};

  for (int index = 0; index < size; index++) {
    number = std::abs(numbers[i]);

    if (number > 5) {
      if (number % 2 == 0) {
        for (int i = 2; i <= number / 2; ++i) {
          for (int j = i ; <= number / 2; ++j) {
            if(isPrime(i) && isPrime(j)) {
              if (i + j == number) {
                this->tempVector.push_back(i);
                this->tempVector.push_back(j);
              }
            }
            
          }
        }
      } else {
        for (int i = 2; i <= number / 2; ++i) {
          for (int j = i; j <= number / 2; ++j) {
            for (int k = j; k <= number / 2; ++k) {
              if(isPrime(i) && isPrime(j) && isPrime(k)) {
                if (i + j == number) {
                  this->tempVector.push_back(i);
                  this->tempVector.push_back(j);
                  this->tempVector.push_back(k);
                }
              }
            } 
          }
        }
      }
    }
    this->resultVector.push_back(tempVector);
    tempVector = {};
    
  }
  return this->resultVector;
}