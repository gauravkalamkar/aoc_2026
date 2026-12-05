#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>

const std::string data_file = "data.txt";
const std::string sample_file = "sample.txt";

const std::vector<char> barcode_characters = {'r', 'o', 'y', 'g', 'b', 'v'};
constexpr char bad_condition = '?';

bool build_instruction(const std::string& barcode,
                       std::size_t length,
                       std::string& instruction)
{
    instruction.assign(length, '\0');
    for (std::size_t i = 0; i < barcode.size(); ++i)
    {
        if (barcode[i] == bad_condition)
            continue;

        char& instruction_character = instruction[i % length];
        if (instruction_character != '\0' &&
            instruction_character != barcode[i])
        {
            return false;
        }
        instruction_character = barcode[i];
    }

    for (char& instruction_character : instruction)
    {
        if (instruction_character == '\0')
            instruction_character = barcode_characters.front();
    }

    return true;
}

std::string find_shortest_instruction(const std::string& barcode)
{
    for (std::size_t length = 1; length <= barcode.size(); ++length)
    {
        std::string instruction;
        if (build_instruction(barcode, length, instruction))
            return instruction;
    }
    return {};
}

void logic(const std::string& file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file " << file_path << ".\n";
        return;
    }

    std::uint64_t total_cost = 0;
    std::string line;

    std::cout << file_path << ":\n";
    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        const std::string instruction = find_shortest_instruction(line);
        if (instruction.empty())
        {
            std::cerr << "No instruction found for: " << line << '\n';
            continue;
        }

        std::cout << line << " -> " << instruction
                  << " (cost " << instruction.size() << ")\n";
        total_cost += instruction.size();
    }

    std::cout << "Total cost: " << total_cost << "\n\n";
}

void logic_part2(const std::string& file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file " << file_path << ".\n";
        return;
    }

    std::string barcode;
    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        barcode += line;
    }

    if (barcode.empty())
    {
        std::cerr << "Error: No barcode data found in " << file_path << ".\n";
        return;
    }

    const std::string instruction = find_shortest_instruction(barcode);
    if (instruction.empty())
    {
        std::cerr << "No instruction found for combined barcode in "
                  << file_path << ".\n";
        return;
    }

    std::cout << file_path << " combined barcode: "
              << barcode.size() << " characters\n"
              << "Shortest instruction: " << instruction
              << " (cost " << instruction.size() << ")\n\n";
}

int main()
{
    logic(data_file);
    logic(sample_file);
    logic_part2(data_file);
    logic_part2(sample_file);
    return 0;
}
