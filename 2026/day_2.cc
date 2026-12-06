#include <unordered_map>
#include <print>

#include "input_parser.h"

int main(int argc, char** argv) {
    std::ifstream in(argv[1]);
    InputParser<std::string> input_parser(in);
    input_parser.ParseStringLine<0>();
    auto input = std::move(input_parser).Build();
    
    std::string pattern = "roygbv";
    std::unordered_map<char, size_t> position_map;
    std::unordered_map<char, std::unordered_map<char, int>> distance;
    for (size_t i = 0 ; i < pattern.size() ; ++i) {
        distance[pattern[i]][pattern[i]] = 6;
        position_map[pattern[i]] = i;
        for (size_t j = i+1 ; j < pattern.size() ; ++j) {
            distance[pattern[i]][pattern[j]] = j - i;
            distance[pattern[j]][pattern[i]] = i - j + 6;
        }
    }

    int result = 0;
    char previous = 'r';
    std::unordered_map<char, int> counts;
    for (char c : std::get<0>(input)) {
        result += distance[previous][c];
        previous = c;
        counts[c]++;
    }

    std::println("{}", result);

    int remaining = std::get<0>(input).size();
    previous = 'r';
    result = 0;
    while (remaining) {
        if (counts[previous]) {
            result += counts[previous]*6;
            remaining -= counts[previous];
            counts[previous] = 0;
            continue;
        }
        int travelled = 5;
        for (int i = (position_map[previous] + 5)%6; ; i = (i+5)%6) {
            if(counts[pattern[i]]) {
                result += travelled;
                counts[pattern[i]]--;
                remaining--;
                previous = pattern[i];
                break;
            } else {
                travelled--;
            }
        }
    }
    std::println("{}", result);
    return 0;
}
