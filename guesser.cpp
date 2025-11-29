// guesser.cpp
#include <iostream>
#include <random>
#include <ctime>
#include <limits>

int main() {
  std::mt19937 rng(std::time(nullptr));              // random engine
  std::uniform_int_distribution<int> dist(1, 100);   // 1-100 range

  int best_score = std::numeric_limits<int>::max();  // start with "infinity"
  char play_again = 'y';

  std::cout << "=== Welcom to the Number Guessing Game!! ===\n\n";

  while (play_again == 'y' || play_again == 'Y') {
    int target = dist(rng);                          // new secret number each round
    int attempts = 0;
    int guess;

    std::cout << "I picked a number between 1 and 100.\n";

    while (true) {
      std::cout << "Your guess: ";

      // --- INPUT VALIDATION START ---
      while (!(std::cin >> guess)) {
        // User typed something that's not a number (letters, symbols, etc.)
        std::cin.clear();
        // Discard bad inputs
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number: ";
      }

      // Also reject numbers outside 1 - 100
      if (guess < 1 || guess > 100) {
        std::cout << "Please guess between 1 and 100!\n";
        continue; // skip the rest of this loop iteration
      }
      // --- INPUT VALIDATION END ---

      ++attempts;

      if (guess < target) {
        std::cout << "Higher!\n";
      }
      else if (guess > target) {
        std::cout << "Lower!\n";
      }
      else {
        std::cout << "Correct! You got it in " << attempts << " attempts!\n";
        // Update best score if first play or high score
        if (attempts < best_score) {
          best_score = attempts;
          std::cout << "NEW BEST SCORE!!!\n";
        }

        std::cout << "Current best score: ";
        if (best_score == std::numeric_limits<int>::max())
          std::cout << "none yet\n";
        else
          std::cout << best_score << " attempts\n";
        break;
      }
    }
    
    // --- PLAY AGAIN? ---
    std::cout << "\nPlay again? (y/n): ";
    std::cin >> play_again;

    // Clear any leftover junk from pressing Enter after typing y/n
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "\n";
  }

  std::cout << "Thanks for playing!! :)";
  if (best_score != std::numeric_limits<int>::max())
    std::cout << " Your best score: " << best_score << " attempts. \n";
  else 
    std::cout << "\n";
  
  return 0;
}


























