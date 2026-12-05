
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cstdint>
#include <cstddef>


const std::vector<char> pattern = {'r', 'o', 'y', 'g', 'b', 'v' };
const std::string data_file = "data.txt";
const std::string sample_file = "sample.txt";
constexpr char start = 'r';

void logic (const std::string& file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file.\n";
        return;
    }
    std::string line;
    while(std::getline(file, line))
    {
        // Process each line
        char current_pos = start;
        int count = 0;
        for (const char& c : line)
        {
            if(current_pos == c)
            {
                count+=pattern.size();
            }
            else
            {
                auto it = std::find(pattern.begin(), pattern.end(), current_pos);
                auto jt = std::find(pattern.begin(), pattern.end(), c);
                if (it != pattern.end() && jt != pattern.end())
                {
                    int distance = std::distance(it, jt);

                    if (distance < 0)
                    {
                        distance += pattern.size();
                    }
                    count += distance;
                }
                current_pos = c;
            }
        }

        std::printf("A robot with program %s would travel a total distance of %d units.\n", line.c_str(), count);

        // second part of the logic
        auto copy = line;
        std::sort(copy.begin(), copy.end(), [&](char a, char b) {
            auto it_a = std::find(pattern.begin(), pattern.end(), a);
            auto it_b = std::find(pattern.begin(), pattern.end(), b);
            return std::distance(pattern.begin(), it_a) > std::distance(pattern.begin(), it_b);
        });
        std::printf("The sorted program is: ");
        for(const char& c : copy)
        {
            std::printf("%c", c);
        }
        current_pos = copy.begin()[0];
        count = 0;
        for (const char& c : copy)
        {
            if(current_pos == c)
            {
                count+=pattern.size();
            }
            else
            {
                auto it = std::find(pattern.begin(), pattern.end(), current_pos);
                auto jt = std::find(pattern.begin(), pattern.end(), c);
                if (it != pattern.end() && jt != pattern.end())
                {
                    int distance = std::distance(it, jt);

                    if (distance < 0)
                    {
                        distance += pattern.size();
                    }
                    count += distance;
                }
                current_pos = c;
            }
        }

        std::printf("\nA robot with program %s would travel a total distance of %d units.\n\n\n", copy.c_str(), count);

    }
    file.close();
    // Your logic here

}

int main()
{

    logic(data_file);
    logic(sample_file);
    return 0;
}