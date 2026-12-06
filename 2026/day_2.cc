#include <unordered_map>
#include <print>

#include "input_parser.h"

int main(int argc, char** argv) {
    std::ifstream in(argv[1]);
    InputParser<std::string> input_parser(in);
    input_parser.ParseStringLine<0>();
    auto input = std::move(input_parser).Build();
    
    std::string pattern = "roygbv";
    std::unordered_map<char, std::unordered_map<char, int>> distance;
    for (size_t i = 0 ; i < pattern.size() ; ++i) {
        for (size_t j = i ; j < pattern.size() ; ++j) {
            if (i == j) {
                distance[pattern[i]][pattern[j]] = 6;
            }
            distance[pattern[i]][pattern[j]] = j - i;
            distance[pattern[j]][pattern[i]] = i - j + 6;
        }
    }

    int result = 0;
    char previous = 'r';
    for (char c : std::get<0>(input)) {
        result += distance[previous][c];
        previous = c;
    }

    std::println("{}", result);
    return 0;
}
