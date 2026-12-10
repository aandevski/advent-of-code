#include <print>
#include <string>

#include "input_parser.h"

int main(int argc, char** argv) {
    std::ifstream in(argv[1]);
    InputParser<std::vector<std::string>> input_parser(in);
    input_parser.ParseStringsUntilEof<0>();
    auto input = std::move(input_parser).Build();
    
    int squares = 0;

    std::vector<std::string>& m = std::get<0>(input);

    for (int i = 0 ; i < m.size() ; ++i) {
        for (int j = 0 ; j < m[0].size() ; ++j) {
            int square_edge_size = 1;
            while (i + square_edge_size < m.size() && j + square_edge_size < m[0].size()) {
                if (m[i][j] == '#' && m[i+square_edge_size][j] == '#' && m[i][j+square_edge_size] == '#' && m[i+square_edge_size][j+square_edge_size] == '#') {
                    ++squares;
                }
                ++square_edge_size;
            }
        }
    }

    std::println("{}", squares);

    int squares_including_vertical = 0;
    for (int i = 0 ; i < m.size() ; ++i) {
        for (int j = 0 ; j < m[0].size() ; ++j) {
            for(int i_offset = 0 ; i + i_offset < m.size() ; ++i_offset) {
                for (int j_offset = 1 ; j + j_offset < m[0].size() ; ++j_offset) {
                    if (m[i][j] != '#') continue;
                    int i2 = i+i_offset;
                    int j2 = j+j_offset;
                    if (m[i2][j2] != '#') continue;
                    int i3 = i2+j_offset;
                    int j3 = j2-i_offset;
                    if (i3 >= m.size() || 0 > j3 || j3 >= m[0].size() || m[i3][j3] != '#') continue;
                    int i4 = i3-i_offset;
                    int j4 = j3-j_offset;
                    if (0 > i4 || i4 >= m.size() || 0 > j4 || j4 >= m[0].size() || m[i4][j4] != '#') continue;
                    ++squares_including_vertical;
                }
            }
        }
    }

    std::println("{}", squares_including_vertical);

    return 0;
}
