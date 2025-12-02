#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <vector>
#include <array>
#include <algorithm>

enum class Mark {
    Grey,
    Yellow,
    Green
};

std::vector<std::string> add_words(const std::string& filename) {
    std::ifstream file(filename);

    if (!file) {
        std::cerr << "Couldn't open word file.";
    }

    std::vector<std::string> words;
    std::string word;
    while (std::getline(file, word)) {
        words.push_back(word);
    }

    return words;
}

std::string pick_word(std::vector<std::string> words) {
    std::string picked_word{};
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<std::size_t> dist(0, words.size() - 1);
    picked_word = words[dist(rng)];
    for (auto &c : picked_word) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return picked_word;
}

void print_coloured(const std::array<Mark, 5>& marks, std::string& guess) {

    for (int i = 0; i < 5; i++) {
        std::string colour;
        switch (marks[i]) {
            case Mark::Green:  colour = "\x1b[42;30m"; break;
            case Mark::Yellow: colour = "\x1b[43;30m"; break;
            case Mark::Grey:   colour = "\x1b[47;30m"; break;
        }

        std::cout << colour << ' ' << (char)std::toupper(guess[i]) << ' ' << "\x1b[0m";
    }

    std::cout << "\n";

}

std::array<Mark, 5> evaluate(const std::string& hidden_word, const std::string& guess) {
    std::array<Mark, 5> marks;
    std::array<int, 26> counts{};
    for (char c : hidden_word) {
        counts[c - 'a']++;
    }

    for (int i = 0; i < 5; i++) {
        if (hidden_word[i] == guess[i]) {
            marks[i] = Mark::Green;
            counts[guess[i] - 'a']--;
        } else {
            marks[i] = Mark::Grey;
        }
    }

    for (int i = 0; i < 5; i++) {
        if (marks[i] == Mark::Grey) {
            char g = guess[i];
            if (counts[g - 'a'] > 0) {
                marks[i] = Mark::Yellow;
                counts[g - 'a']--;
            }
        }
    }

    return marks;

}


int main() {
    auto words = add_words("words5.txt");
    std::string hidden_word {pick_word(words)};
    
    std::cout << "\n\n====================Welcome To Wordle====================\n\n";
    std::cout << "Guess the word in 6 tries\n";
    std::cout << "Each guess must be a valid 5-letter word\n";

    for (int guess_number = 1; guess_number < 7; guess_number++) {

        std::string guess;

         // read & validate
        while (true) {
            std::cout << "\nEnter guess #" << guess_number << ": ";
            if (!std::getline(std::cin >> std::ws, guess)) {
                std::cerr << "Input closed.\n";
                return 1;
            }

            for (auto &ch : guess) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));

            if (guess.size() != 5) {
                std::cout << "Word must be exactly 5 letters.\n";
                continue;
            }

            bool letters_only = true;
            for (unsigned char ch : guess) {
                if (!std::isalpha(ch)) { letters_only = false; break; }
            }
            if (!letters_only) {
                std::cout << "Letters only, no digits/symbols.\n";
                continue;
            }

            if (std::find(words.begin(), words.end(), guess) != words.end()) {
                break;
            } else {
                std::cout << guess << " is not a real word!\n";
                continue;
            }

        }

        auto marks = evaluate(hidden_word, guess);
        print_coloured(marks, guess);

        if (guess == hidden_word) {
            std::cout << "You got it " << guess_number << (guess_number == 1 ? " try!\n" : " tries!\n");
            return 0;
        }

    }

    
    std::cout << "Unlucky. The word was: " << hidden_word << "\n";
    return 0;
}