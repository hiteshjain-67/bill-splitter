#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

std::string ask(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) std::exit(0);
    return line;
}

double askNumber(const std::string& prompt, double min, double max) {
    while (true) {
        try {
            double v = std::stod(ask(prompt));
            if (v >= min && v <= max) return v;
        } catch (const std::exception&) {
        }
        std::cout << "Invalid value, try again.\n";
    }
}

int main() {
    int n = static_cast<int>(askNumber("Number of people (2-50): ", 2, 50));
    std::vector<std::string> names(n);
    std::vector<long long> balance(n, 0);  // in paise
    for (int i = 0; i < n; i++) names[i] = ask("Name " + std::to_string(i + 1) + ": ");

    long long total = 0;
    while (true) {
        for (int i = 0; i < n; i++) std::cout << i + 1 << ". " << names[i] << "\n";
        int payer = static_cast<int>(askNumber("Who paid? (number, 0 to finish): ", 0, n));
        if (payer == 0) break;
        long long paise = static_cast<long long>(askNumber("Amount: ", 0.01, 1e9) * 100 + 0.5);
        balance[payer - 1] += paise;
        total += paise;
    }

    for (int i = 0; i < n; i++) balance[i] -= total / n + (i < total % n ? 1 : 0);

    std::printf("\nTotal spent: %.2f\n", total / 100.0);
    while (true) {
        auto low = std::min_element(balance.begin(), balance.end());
        auto high = std::max_element(balance.begin(), balance.end());
        long long pay = std::min(-*low, *high);
        if (pay <= 0) break;
        std::printf("%s pays %s %.2f\n", names[low - balance.begin()].c_str(),
                    names[high - balance.begin()].c_str(), pay / 100.0);
        *low += pay;
        *high -= pay;
    }
    std::printf("All settled after these payments.\n");
}
