#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<algorithm>
#include<array>
#include<cstdint>
#include<cstddef>
#include<set>
#include<utility>


const std::string data_file = "data.txt";
const std::string sample_file = "sample.txt";
constexpr char tree = '#';
constexpr char ground = '.';

using Point = std::pair<std::ptrdiff_t, std::ptrdiff_t>;

bool is_tree(const std::vector<std::vector<char>>& map, const Point& point)
{
    const auto [row, col] = point;
    return row >= 0 && col >= 0 &&
        static_cast<size_t>(row) < map.size() &&
        static_cast<size_t>(col) < map[static_cast<size_t>(row)].size() &&
        map[static_cast<size_t>(row)][static_cast<size_t>(col)] == tree;
}

void logic (const std::string& file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file.\n";
        return;
    }

    // find all maps till end of file
    while(!file.eof())
    {
        std::string line;
        std::vector<std::vector<char>> map;
        while(std::getline(file, line))
        {
            if (line.empty())
                break; // Skip blank lines
            std::vector<char> row(line.begin(), line.end());
            map.push_back(row);
        }

        for (const auto& row : map)
        {
            for (const auto& cell : row)
            {
                std::cout << cell;
            }
            std::cout << "\n";
        }
        std::cout << "\n\n";


        //step1 count the trees in the map which forms square
        int64_t tree_count = 0;
        for (size_t i = 0; i < map.size(); ++i)
        {
            for (size_t j = 0; j < map[i].size(); ++j)
            {
                if (map[i][j] != tree)
                    continue;

                for (size_t side = 1; i + side < map.size(); ++side)
                {
                    const size_t right = j + side;
                    const size_t bottom = i + side;
                    if (right >= map[i].size() || right >= map[bottom].size())
                        break;

                    if (map[i][right] == tree &&
                        map[bottom][j] == tree &&
                        map[bottom][right] == tree)
                    {
                        ++tree_count;
                    }
                }
            }
        }
        std::cout << "Tree count: " << tree_count << "\n";


        // Count distinct squares whose sides are not horizontal or vertical.
        std::set<std::array<Point, 4>> rotated_squares;
        std::vector<Point> trees;
        for (size_t i = 0; i < map.size(); ++i)
        {
            for (size_t j = 0; j < map[i].size(); ++j)
            {
                if (map[i][j] == tree)
                    trees.emplace_back(static_cast<std::ptrdiff_t>(i),
                                       static_cast<std::ptrdiff_t>(j));
            }
        }

        for (size_t i = 0; i < trees.size(); ++i)
        {
            for (size_t j = i + 1; j < trees.size(); ++j)
            {
                const auto [row1, col1] = trees[i];
                const auto [row2, col2] = trees[j];
                const auto dr = row2 - row1;
                const auto dc = col2 - col1;

                if (dr == 0 || dc == 0)
                    continue;

                for (const auto direction : {-1, 1})
                {
                    const Point offset{-direction * dc, direction * dr};
                    const Point third{row1 + offset.first, col1 + offset.second};
                    const Point fourth{row2 + offset.first, col2 + offset.second};

                    if (is_tree(map, third) && is_tree(map, fourth))
                    {
                        std::array<Point, 4> corners{
                            trees[i], trees[j], third, fourth
                        };
                        std::sort(corners.begin(), corners.end());
                        rotated_squares.insert(corners);
                    }
                }
            }
        }
        std::cout << "Rotated tree count: " << tree_count + rotated_squares.size() << "\n";

    }
    file.close();

}

int main()
{

    logic(data_file);
    logic(sample_file);
    return 0;
}