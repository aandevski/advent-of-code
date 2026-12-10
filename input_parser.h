#include <fstream>
#include <string>
#include <tuple>
#include <vector>

template <typename... Args>
class InputParser {
    public:
        InputParser(std::ifstream& stream) : stream_(stream) {}

        template <std::size_t I>
        InputParser& ParseIntLinesUntilEof() {
            std::vector<int64_t> numbers;
            for (std::string line; std::getline(stream_, line); ) {
                numbers.push_back(std::stoll(line));
            }
            std::get<I>(parsed_) = std::move(numbers);
            return *this;
        }

        template <std::size_t I>
        InputParser& ParseStringsUntilEof() {
            for (std::string line; std::getline(stream_, line); ) {
                std::get<I>(parsed_).push_back(std::move(line));
            }
            return *this;
        }

        template <std::size_t I>
        InputParser& ParseStringLine() {
            std::string& buffer = std::get<I>(parsed_);
            std::getline(stream_, buffer);
            return *this;
        }

        std::tuple<Args...> Build() && {
            return std::move(parsed_);
        }
    private:
        std::ifstream& stream_;
        std::tuple<Args...> parsed_;
};

