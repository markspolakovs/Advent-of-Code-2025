#include <aoc.h>
#include <regex>

class Day2 : public AOC {
    using AOC::AOC;

private:
    long test(std::regex ex) {
        long result = 0;
        read_input_chunks(',', [&] (std::string chunk) {
            auto hyph = chunk.find('-');
            auto from = std::atol(chunk.substr(0, hyph).c_str());
            auto til = std::atol(chunk.substr(hyph+1).c_str());
            DEBUGF("Process: %ld-%ld\n", from, til);
            for (auto i = from; i <= til; i++) {
                DEBUGF("Test: %ld\n", i);
                // TODO: horrifically inefficient
                if (std::regex_match(std::to_string(i), ex)) result += i;
            }
        });
        return result;
    }

public:
    void solve_part1() override {
        std::regex dup_re(R"(([0-9]+)\1)");
        printf("Result: %ld\n", test(dup_re));
    }
    void solve_part2() override {
        std::regex dup2_re(R"(([0-9]+)\1+)");
        printf("Result: %ld\n", test(dup2_re));
    }
};

RunAOC(Day2)
