#include <algorithm>
#include <array>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

const std::string data_file = "data.txt";
const std::string sample_file = "sample.txt";

using Graph = std::map<int, std::set<int>>;

bool parse_integer(const std::string& text, int& value)
{
    try
    {
        std::size_t parsed = 0;
        value = std::stoi(text, &parsed);
        return parsed == text.size();
    }
    catch (const std::exception&)
    {
        return false;
    }
}

bool read_graph(const std::string& file_path, Graph& graph)
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file " << file_path << ".\n";
        return false;
    }

    std::string line;
    std::size_t line_number = 0;
    while (std::getline(file, line))
    {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        const std::size_t dash = line.find('-');
        int left = 0;
        if (dash == std::string::npos ||
            !parse_integer(line.substr(0, dash), left))
        {
            std::cerr << "Invalid connection at " << file_path
                      << " line " << line_number << ".\n";
            return false;
        }

        graph[left];
        std::istringstream neighbors(line.substr(dash + 1));
        std::string token;
        while (std::getline(neighbors, token, ','))
        {
            int right = 0;
            if (!parse_integer(token, right) || right == left)
            {
                std::cerr << "Invalid connection at " << file_path
                          << " line " << line_number << ".\n";
                return false;
            }
            graph[left].insert(right);
            graph[right].insert(left);
        }
    }

    if (graph.empty())
    {
        std::cerr << "Error: No connections found in " << file_path << ".\n";
        return false;
    }
    return true;
}

bool build_grid(const Graph& graph,
                std::vector<int>& grid,
                std::size_t& side,
                std::map<int, std::pair<std::size_t, std::size_t>>& positions)
{
    side = 1;
    while (side * side < graph.size())
        ++side;
    if (side * side != graph.size() || side < 2)
        return false;

    std::vector<int> corners;
    for (const auto& [number, neighbors] : graph)
    {
        if (neighbors.size() == 2)
            corners.push_back(number);
        else if (neighbors.size() < 2 || neighbors.size() > 4)
            return false;
    }
    if (corners.size() != 4)
        return false;

    const auto distances_from = [&](int start) {
        std::map<int, std::size_t> distances{{start, 0}};
        std::deque<int> pending{start};
        while (!pending.empty())
        {
            const int current = pending.front();
            pending.pop_front();
            for (int neighbor : graph.at(current))
            {
                if (distances.count(neighbor) == 0)
                {
                    distances[neighbor] = distances.at(current) + 1;
                    pending.push_back(neighbor);
                }
            }
        }
        return distances;
    };

    const int origin = corners.front();
    const auto origin_distances = distances_from(origin);
    if (origin_distances.size() != graph.size())
        return false;

    std::vector<int> adjacent_corners;
    std::size_t opposite_corners = 0;
    for (int corner : corners)
    {
        if (corner == origin)
            continue;
        const std::size_t distance = origin_distances.at(corner);
        if (distance == side - 1)
            adjacent_corners.push_back(corner);
        else if (distance == 2 * (side - 1))
            ++opposite_corners;
    }
    if (adjacent_corners.size() != 2 || opposite_corners != 1)
        return false;

    const auto row_corner_distances = distances_from(adjacent_corners[0]);
    const auto col_corner_distances = distances_from(adjacent_corners[1]);
    if (row_corner_distances.size() != graph.size() ||
        col_corner_distances.size() != graph.size())
    {
        return false;
    }

    grid.assign(graph.size(), 0);
    std::vector<bool> occupied(graph.size(), false);
    positions.clear();
    for (const auto& [number, _] : graph)
    {
        const long long row_numerator =
            static_cast<long long>(origin_distances.at(number)) +
            static_cast<long long>(row_corner_distances.at(number)) -
            static_cast<long long>(side - 1);
        const long long col_numerator =
            static_cast<long long>(origin_distances.at(number)) +
            static_cast<long long>(col_corner_distances.at(number)) -
            static_cast<long long>(side - 1);
        if (row_numerator < 0 || col_numerator < 0 ||
            row_numerator % 2 != 0 || col_numerator % 2 != 0)
        {
            return false;
        }

        const std::size_t row = static_cast<std::size_t>(row_numerator / 2);
        const std::size_t col = static_cast<std::size_t>(col_numerator / 2);
        if (row >= side || col >= side ||
            occupied[row * side + col])
        {
            return false;
        }

        positions[number] = {row, col};
        grid[row * side + col] = number;
        occupied[row * side + col] = true;
    }

    for (const auto& [number, neighbors] : graph)
    {
        const auto [row, col] = positions.at(number);
        const std::size_t expected_degree =
            static_cast<std::size_t>(row > 0) +
            static_cast<std::size_t>(row + 1 < side) +
            static_cast<std::size_t>(col > 0) +
            static_cast<std::size_t>(col + 1 < side);
        if (neighbors.size() != expected_degree)
            return false;

        for (int neighbor : neighbors)
        {
            const auto [neighbor_row, neighbor_col] = positions.at(neighbor);
            const std::size_t row_distance = row > neighbor_row
                ? row - neighbor_row : neighbor_row - row;
            const std::size_t col_distance = col > neighbor_col
                ? col - neighbor_col : neighbor_col - col;
            if (row_distance + col_distance != 1)
                return false;
        }
    }

    return true;
}

bool logic(const std::string& file_path)
{
    Graph graph;
    if (!read_graph(file_path, graph))
        return false;

    std::vector<int> grid;
    std::size_t side = 0;
    std::map<int, std::pair<std::size_t, std::size_t>> positions;
    if (!build_grid(graph, grid, side, positions))
    {
        std::cerr << "Error: Connections in " << file_path
                  << " do not form a square grid.\n";
        return false;
    }

    std::cout << file_path << " grid:\n";
    for (std::size_t row = 0; row < side; ++row)
    {
        for (std::size_t col = 0; col < side; ++col)
        {
            if (col != 0)
                std::cout << ' ';
            std::cout << grid[row * side + col];
        }
        std::cout << '\n';
    }
    std::cout << "Middle number: " << grid[(side / 2) * side + side / 2]
              << "\n\n";
    return true;
}

bool logic_part2(const std::string& file_path,
                 int target_id,
                 const std::array<std::pair<long long, long long>, 3>&
                     anchor_coordinates)
{
    Graph graph;
    if (!read_graph(file_path, graph))
        return false;

    std::vector<int> grid;
    std::size_t side = 0;
    std::map<int, std::pair<std::size_t, std::size_t>> positions;
    if (!build_grid(graph, grid, side, positions))
    {
        std::cerr << "Error: Connections in " << file_path
                  << " do not form a square grid.\n";
        return false;
    }

    std::array<std::pair<std::size_t, std::size_t>, 3> anchor_positions{};
    const std::array<int, 3> anchor_ids = {1, 2, 3};
    const auto target = positions.find(target_id);

    for (int anchor_id : anchor_ids)
    {
        if (graph.count(anchor_id) == 0)
        {
            std::cerr << "Error: Anchor light " << anchor_id
                      << " is missing from " << file_path << ".\n";
            return false;
        }
    }
    if (target == positions.end())
    {
        std::cerr << "Error: Target light " << target_id
                  << " is missing from " << file_path << ".\n";
        return false;
    }
    for (std::size_t anchor = 0; anchor < anchor_ids.size(); ++anchor)
        anchor_positions[anchor] = positions.at(anchor_ids[anchor]);

    const std::array<std::pair<int, int>, 4> directions = {{
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    }};
    const auto [anchor_x, anchor_y] = anchor_coordinates[0];
    bool orientation_found = false;
    std::pair<int, int> selected_column_direction{};
    std::pair<int, int> selected_row_direction{};
    std::pair<long long, long long> target_coordinates{};

    for (const auto& column_direction : directions)
    {
        for (const auto& row_direction : directions)
        {
            if (column_direction.first * row_direction.first +
                column_direction.second * row_direction.second != 0)
            {
                continue;
            }

            const auto coordinate_for = [&](const auto& position) {
                const long long row_delta =
                    static_cast<long long>(position.first) -
                    static_cast<long long>(anchor_positions[0].first);
                const long long column_delta =
                    static_cast<long long>(position.second) -
                    static_cast<long long>(anchor_positions[0].second);
                return std::pair<long long, long long>{
                    anchor_x + row_delta * row_direction.first +
                        column_delta * column_direction.first,
                    anchor_y + row_delta * row_direction.second +
                        column_delta * column_direction.second
                };
            };

            if (coordinate_for(anchor_positions[1]) != anchor_coordinates[1] ||
                coordinate_for(anchor_positions[2]) != anchor_coordinates[2])
            {
                continue;
            }

            target_coordinates = coordinate_for(target->second);
            selected_column_direction = column_direction;
            selected_row_direction = row_direction;
            orientation_found = true;
            break;
        }
        if (orientation_found)
            break;
    }

    if (!orientation_found)
    {
        std::cerr << "Error: Anchor coordinates do not match a rotation or "
                  << "reflection of the grid in " << file_path << ".\n";
        return false;
    }

    for (std::size_t anchor = 0; anchor < anchor_ids.size(); ++anchor)
    {
        const long long row_delta =
            static_cast<long long>(anchor_positions[anchor].first) -
            static_cast<long long>(anchor_positions[0].first);
        const long long column_delta =
            static_cast<long long>(anchor_positions[anchor].second) -
            static_cast<long long>(anchor_positions[0].second);
        const std::pair<long long, long long> verified_coordinates{
            anchor_x + row_delta * selected_row_direction.first +
                column_delta * selected_column_direction.first,
            anchor_y + row_delta * selected_row_direction.second +
                column_delta * selected_column_direction.second
        };
        std::cout << file_path << " anchor " << anchor_ids[anchor]
                  << " coordinates: (" << verified_coordinates.first << ", "
                  << verified_coordinates.second << ") [matched]\n";
    }

    std::cout << file_path << " light " << target_id << " coordinates: ("
              << target_coordinates.first << ", "
              << target_coordinates.second << ")\n";
    return true;
}

int main()
{
    const bool data_ok = logic(data_file);
    const bool sample_ok = logic(sample_file);
    const bool data_part2_ok = logic_part2(
        data_file, 2026, {{{47, 30}, {29, 59}, {56, 35}}});
    const bool sample_part2_ok = logic_part2(
        sample_file, 7, {{{11, 20}, {10, 22}, {12, 20}}});
    return data_ok && sample_ok && data_part2_ok && sample_part2_ok ? 0 : 1;
}
