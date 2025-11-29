#include <iostream>
#include <random>
#include <ctime>

int main() {
  std::mt19937 rng(std::time(nullptr));
  std::uniform_int_distribution<int> dist(1, 100);
  int target = dist(rng);

  std::cout << "=== Number Guessing Game ===\n";
  std::cout << "I picked a number 1-100. Try to guess that number!\n";

  int guess, attempts = 0;
  while (true) {
    std::cout << "Your guess: ";
    std::cin >> guess;
    ++attempts;
    
    if (guess < target) {
      std::cout << "You should guess higher!\n";
    }
    else if (guess > target) {
      std::cout << "You should guess lower!\n";
    }
    else {
      std::cout << "Correct! It took you " << attempts << " attempts.\n";
      break;
    }
  }

  return 0;
}
