#include <map>
#include <numeric>
#include <print>

#include "input_parser.h"

int main(int argc, char** argv) {
    std::ifstream in(argv[1]);
    InputParser<std::vector<int64_t>> input_parser(in);
    input_parser.ParseIntLines<0>();
    auto input = std::move(input_parser).Build();
    
    std::vector<int64_t>& ids = std::get<0>(input);
    std::map<int64_t, int64_t> counts;
    for (auto x : ids) {
        counts[x]++;
    }
    std::vector<std::pair<int64_t, int64_t>> counted_pairs;
    std::transform(counts.begin(), counts.end(), std::back_inserter(counted_pairs), [](const auto& entry) -> std::pair<int64_t, int64_t> {
        const auto& [id, count] = entry;
        return std::make_pair(id, count);
    });
    std::sort(counted_pairs.begin(), counted_pairs.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    int64_t result_part_1 = std::accumulate(counted_pairs.begin(), counted_pairs.begin()+3, 1, [](int64_t accumulator, const auto& entry) {
        return accumulator * entry.first;
    });
    std::println("{}", result_part_1);
    int64_t result_part_2 = std::accumulate(counted_pairs.rbegin(), counted_pairs.rbegin()+3, 1, [](int64_t accumulator, const auto& entry) {
        return accumulator * entry.first;
    });
    std::println("{}", result_part_2);
    return 0;
}
