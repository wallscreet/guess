// guess_leaderboard.cpp
#include <iostream>
#include <random>
#include <ctime>
#include <limits>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

// Simple struct to hold one leaderboard entry
struct Entry {
    std::string initials;
    int score;      // fewer guesses = better

    // For sorting: lower score is better
    bool operator<(const Entry& other) const {
        return score < other.score;
    }
};

const std::string SCORE_FILE = "leaderboard.txt";
const int MAX_ENTRIES = 15;

// Load leaderboard from file
std::vector<Entry> load_leaderboard() {
    std::vector<Entry> entries;
    std::ifstream file(SCORE_FILE);
    if (!file.is_open()) return entries;  // file doesn't exist yet → empty

    std::string initials;
    int score;
    while (file >> initials >> score) {
        entries.push_back({initials, score});
    }
    std::sort(entries.begin(), entries.end());
    return entries;
}

// Save leaderboard (top 15 only)
void save_leaderboard(const std::vector<Entry>& entries) {
    std::ofstream file(SCORE_FILE);
    int count = 0;
    for (const auto& e : entries) {
        if (count++ >= MAX_ENTRIES) break;
        file << e.initials << " " << e.score << "\n";
    }
}

// Print current leaderboard
void print_leaderboard(const std::vector<Entry>& entries) {
    std::cout << "\n=== TOP " << MAX_ENTRIES << " SCORES ===\n";
    if (entries.empty()) {
        std::cout << "No scores yet. Be the first!\n";
    } else {
        int rank = 1;
        for (const auto& e : entries) {
            if (rank > MAX_ENTRIES) break;
            std::cout << "#" << rank << "  " << e.initials << "  →  " << e.score << " guess";
            if (e.score != 1) std::cout << "es";
            std::cout << "\n";
            ++rank;
        }
    }
    std::cout << "\n";
}

int main() {
    std::mt19937 rng(std::time(nullptr));
    std::uniform_int_distribution<int> dist(1, 100);

    auto leaderboard = load_leaderboard();
    char play_again = 'y';

    std::cout << "=== Number Guessing Game with Leaderboard! ===\n\n";

    while (play_again == 'y' || play_again == 'Y') {
        int target = dist(rng);
        int attempts = 0;
        int guess;

        std::cout << "New game! I've picked a number 1–100.\n";

        while (true) {
            std::cout << "Your guess: ";

            while (!(std::cin >> guess)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Please enter a valid number: ";
            }

            if (guess < 1 || guess > 100) {
                std::cout << "Stay between 1 and 100!\n";
                continue;
            }

            ++attempts;

            if (guess < target)      std::cout << "Higher!\n";
            else if (guess > target) std::cout << "Lower!\n";
            else {
                std::cout << "Correct! You got it in " << attempts << " attempt";
                if (attempts != 1) std::cout << "s";
                std::cout << "!\n";

                // Check if this makes the leaderboard
                if (leaderboard.size() < MAX_ENTRIES || attempts < leaderboard.back().score) {
                    std::cout << "\nHIGH SCORE! Enter your initials (3 letters): ";
                    std::string initials;
                    std::cin >> initials;

                    // Force uppercase and limit to 3 chars
                    initials = initials.substr(0, 3);
                    for (char& c : initials) c = std::toupper(c);

                    if (initials.empty()) initials = "???";  // fallback

                    leaderboard.push_back({initials, attempts});
                    std::sort(leaderboard.begin(), leaderboard.end());

                    std::cout << "Added " << initials << " with " << attempts << " guesses!\n";
                }

                print_leaderboard(leaderboard);
                break;
            }
        }

        std::cout << "Play again? (y/n): ";
        std::cin >> play_again;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\n";
    }

    // Save before exit
    save_leaderboard(leaderboard);

    std::cout << "Thanks for playing! Final leaderboard:\n";
    print_leaderboard(leaderboard);

    return 0;
}
