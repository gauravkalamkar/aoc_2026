
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cstdint>
#include <cstddef>


const std::string data_file = "data.txt";
const std::string sample_file = "sample.txt";
constexpr size_t items = 3;

void logic(const std::string& file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << file_path << ".\n";
        return;
    }

    // Map to store each element and its frequency
    std::unordered_map<int, int> counts;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue; // Skip blank lines
        try
        {
            counts[std::stoi(line)]++;
        }
        catch (const std::exception&)
        {
            std::cerr << "Skipping invalid line: " << line << "\n";
        }
    }
    file.close();

    // 2. keep all
    std::vector<std::pair<int, int>> repeated;
    repeated.reserve(counts.size());

    for (const auto& [value, frequency] : counts)
    {
        repeated.emplace_back(value, frequency);
    }

    // 3. Sort

    if (repeated.empty())
    {
        std::cout << "No valid numbers found.\n";
        return;
    }

    std::sort(repeated.begin(), repeated.end(),
        [](const auto& a, const auto& b)
        {
            if (a.second != b.second)
                return a.second > b.second;

            return a.first < b.first;
        });


    // 4. Print the top 3 repeated elements
    std::uint64_t res{1};

    const size_t count = std::min(items, repeated.size());

    std::cout << "Most frequent values:\n";
    for (size_t i = 0; i < count; ++i) {
        std::cout << repeated[i].first << " -> " << repeated[i].second << " times\n";
        res *= repeated[i].first;
    }

    std::cout << "Product of most frequent values: " << res << '\n';


    res = 1;

    std::cout << "\nLeast frequent values:\n";
    for (size_t i = repeated.size() - count; i < repeated.size(); ++i)
    {
        std::cout << repeated[i].first
                << " -> " << repeated[i].second << " times\n";
        res *= repeated[i].first;
    }

    std::cout << "Product of least frequent values: " << res << '\n';
}

int main()
{
    logic(data_file);
    logic(sample_file);
    return 0;
}