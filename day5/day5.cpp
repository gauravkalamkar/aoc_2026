#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

const std::string data_file = "data.txt";
const std::string sample_file = "sample.txt";

struct Button
{
    enum class Type
    {
        append,
        multiply,
        divide,
        replace,
        octal,
        backspace
    };

    Type type;
    std::string first;
    std::string second;
};

bool is_digits(const std::string& value)
{
    return !value.empty() &&
        std::all_of(value.begin(), value.end(), [](unsigned char c) {
            return std::isdigit(c) != 0;
        });
}

std::string normalize_number(std::string value)
{
    const std::size_t first_nonzero = value.find_first_not_of('0');
    if (first_nonzero == std::string::npos)
        return "0";
    value.erase(0, first_nonzero);
    return value;
}

int compare_numbers(const std::string& left, const std::string& right)
{
    const std::string normalized_left = normalize_number(left);
    const std::string normalized_right = normalize_number(right);
    if (normalized_left.size() != normalized_right.size())
        return normalized_left.size() < normalized_right.size() ? -1 : 1;
    if (normalized_left == normalized_right)
        return 0;
    return normalized_left < normalized_right ? -1 : 1;
}

std::string add_numbers(const std::string& left, const std::string& right)
{
    std::string result;
    std::size_t left_pos = left.size();
    std::size_t right_pos = right.size();
    unsigned carry = 0;

    while (left_pos > 0 || right_pos > 0 || carry != 0)
    {
        unsigned digit_sum = carry;
        if (left_pos > 0)
            digit_sum += static_cast<unsigned>(left[--left_pos] - '0');
        if (right_pos > 0)
            digit_sum += static_cast<unsigned>(right[--right_pos] - '0');
        result.push_back(static_cast<char>('0' + digit_sum % 10));
        carry = digit_sum / 10;
    }

    std::reverse(result.begin(), result.end());
    return normalize_number(std::move(result));
}

std::string subtract_numbers(const std::string& left, const std::string& right)
{
    std::string result;
    std::size_t left_pos = left.size();
    std::size_t right_pos = right.size();
    int borrow = 0;

    while (left_pos > 0)
    {
        int digit = left[--left_pos] - '0' - borrow;
        const int subtract_digit = right_pos > 0 ? right[--right_pos] - '0' : 0;
        if (digit < subtract_digit)
        {
            digit += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }
        result.push_back(static_cast<char>('0' + digit - subtract_digit));
    }

    std::reverse(result.begin(), result.end());
    return normalize_number(std::move(result));
}

std::string multiply_numbers(const std::string& left, const std::string& right)
{
    const std::string a = normalize_number(left);
    const std::string b = normalize_number(right);
    if (a == "0" || b == "0")
        return "0";

    std::vector<unsigned> digits(a.size() + b.size(), 0);
    for (std::size_t i = 0; i < a.size(); ++i)
    {
        for (std::size_t j = 0; j < b.size(); ++j)
        {
            digits[i + j + 1] +=
                static_cast<unsigned>(a[i] - '0') *
                static_cast<unsigned>(b[j] - '0');
        }
    }

    for (std::size_t i = digits.size() - 1; i > 0; --i)
    {
        digits[i - 1] += digits[i] / 10;
        digits[i] %= 10;
    }

    std::string result;
    result.reserve(digits.size());
    for (unsigned digit : digits)
        result.push_back(static_cast<char>('0' + digit));
    return normalize_number(std::move(result));
}

std::string divide_numbers(const std::string& dividend,
                           const std::string& divisor)
{
    const std::string normalized_dividend = normalize_number(dividend);
    const std::string normalized_divisor = normalize_number(divisor);
    std::string quotient;
    std::string remainder = "0";

    for (char digit : normalized_dividend)
    {
        if (remainder == "0")
            remainder.assign(1, digit);
        else
            remainder.push_back(digit);
        remainder = normalize_number(std::move(remainder));

        unsigned quotient_digit = 0;
        while (compare_numbers(remainder, normalized_divisor) >= 0)
        {
            remainder = subtract_numbers(remainder, normalized_divisor);
            ++quotient_digit;
        }
        quotient.push_back(static_cast<char>('0' + quotient_digit));
    }

    return normalize_number(std::move(quotient));
}

unsigned divide_by_eight(std::string& value)
{
    unsigned remainder = 0;
    for (char& digit : value)
    {
        const unsigned current = remainder * 10 +
            static_cast<unsigned>(digit - '0');
        digit = static_cast<char>('0' + current / 8);
        remainder = current % 8;
    }
    value = normalize_number(std::move(value));
    return remainder;
}

bool parse_button(const std::string& token, Button& button)
{
    if (token.size() < 3 || token.front() != '[' || token.back() != ']')
        return false;

    const std::string value = token.substr(1, token.size() - 2);
    if (value == "oct")
    {
        button = {Button::Type::octal, {}, {}};
        return true;
    }
    if (value == "bksp")
    {
        button = {Button::Type::backspace, {}, {}};
        return true;
    }

    const std::size_t arrow = value.find("->");
    if (arrow != std::string::npos)
    {
        const std::string from = value.substr(0, arrow);
        const std::string to = value.substr(arrow + 2);
        if (from.size() != 1 || to.size() != 1 ||
            !is_digits(from) || !is_digits(to))
        {
            return false;
        }
        button = {Button::Type::replace, from, to};
        return true;
    }

    if (value.front() == '*' || value.front() == '/')
    {
        const std::string operand = value.substr(1);
        if (!is_digits(operand) ||
            (value.front() == '/' && normalize_number(operand) == "0"))
        {
            return false;
        }
        button = {
            value.front() == '*' ? Button::Type::multiply : Button::Type::divide,
            operand,
            {}
        };
        return true;
    }

    if (value.size() == 1 && is_digits(value))
    {
        button = {Button::Type::append, value, {}};
        return true;
    }

    return false;
}

void apply_button(std::string& display, const Button& button)
{
    switch (button.type)
    {
    case Button::Type::append:
        if (display == "0")
            display = button.first;
        else
            display += button.first;
        break;

    case Button::Type::multiply:
        display = multiply_numbers(display, button.first);
        break;

    case Button::Type::divide:
        display = divide_numbers(display, button.first);
        break;

    case Button::Type::replace:
        std::replace(display.begin(), display.end(),
                     button.first.front(), button.second.front());
        break;

    case Button::Type::octal:
    {
        std::string value = normalize_number(display);
        std::string octal;
        do
        {
            octal.push_back(static_cast<char>('0' + divide_by_eight(value)));
        } while (value != "0");
        std::reverse(octal.begin(), octal.end());
        display = std::move(octal);
        break;
    }

    case Button::Type::backspace:
        if (display.size() == 1)
            display = "0";
        else
            display.pop_back();
        break;
    }
}

void collect_outputs(const std::vector<Button>& buttons,
                     const std::string& display,
                     unsigned presses_remaining,
                     std::set<std::string>& outputs)
{
    outputs.insert(normalize_number(display));
    if (presses_remaining == 0)
        return;

    for (const Button& button : buttons)
    {
        std::string next_display = display;
        apply_button(next_display, button);
        collect_outputs(buttons, next_display, presses_remaining - 1, outputs);
    }
}

bool logic(const std::string& file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file " << file_path << ".\n";
        return false;
    }

    std::string total_output = "0";
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(file, line))
    {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        std::istringstream input(line);
        std::vector<Button> buttons;
        std::string token;
        while (input >> token)
        {
            Button button;
            if (!parse_button(token, button))
            {
                std::cerr << "Invalid button " << token << " in "
                          << file_path << " at line " << line_number << ".\n";
                return false;
            }
            buttons.push_back(std::move(button));
        }

        if (buttons.empty())
            continue;

        std::set<std::string> outputs;
        collect_outputs(buttons, "0", 3, outputs);

        std::string line_total = "0";
        for (const std::string& output : outputs)
            line_total = add_numbers(line_total, output);

        total_output = add_numbers(total_output, line_total);
        std::cout << file_path << " line " << line_number
                  << " distinct outputs: " << outputs.size()
                  << ", output sum: " << line_total << '\n';
    }

    std::cout << file_path << " total output sum: " << total_output << '\n';
    return true;
}

bool logic_part2(const std::string& file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file " << file_path << ".\n";
        return false;
    }

    std::string total_output = "0";
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(file, line))
    {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        std::istringstream input(line);
        std::vector<Button> buttons;
        std::string token;
        while (input >> token)
        {
            Button button;
            if (!parse_button(token, button))
            {
                std::cerr << "Invalid button " << token << " in "
                          << file_path << " at line " << line_number << ".\n";
                return false;
            }
            buttons.push_back(std::move(button));
        }

        if (buttons.empty())
            continue;

        std::set<std::string> visited{"0"};
        std::vector<std::string> pending{"0"};
        std::set<std::string> outputs_within_limit{"0"};

        for (std::size_t current = 0; current < pending.size(); ++current)
        {
            for (const Button& button : buttons)
            {
                std::string next_display = pending[current];
                apply_button(next_display, button);
                if (next_display.size() > 4)
                    continue;

                outputs_within_limit.insert(normalize_number(next_display));

                if (visited.insert(next_display).second)
                    pending.push_back(std::move(next_display));
            }
        }

        std::string line_total = "0";
        for (const std::string& output : outputs_within_limit)
            line_total = add_numbers(line_total, output);

        total_output = add_numbers(total_output, line_total);
        std::cout << file_path << " line " << line_number
                  << " distinct outputs within four digits: "
                  << outputs_within_limit.size()
                  << ", output sum: " << line_total << '\n';
    }

    std::cout << file_path << " Part 2 total output sum: "
              << total_output << '\n';
    return true;
}

int main()
{
    const bool data_ok = logic(data_file);
    const bool sample_ok = logic(sample_file);
    const bool data_part2_ok = logic_part2(data_file);
    const bool sample_part2_ok = logic_part2(sample_file);
    return data_ok && sample_ok && data_part2_ok && sample_part2_ok ? 0 : 1;
}
