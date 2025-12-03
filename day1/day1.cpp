#include <aoc.h>

class Day1 : public AOC {
    using AOC::AOC;

private:
    int dial = 50;
    int landed_on_zero = 0;
    int crossed_zero = 0;
    int processed = 0;

    void apply_rotation(std::string line) {
        auto direction = line[0];
        auto delta = std::atoi(line.substr(1).c_str());
        if (direction == 'L') {
            auto t0 = dial == 0 ? 100 : dial;
            if (delta >= t0) {
                crossed_zero += 1 + ((delta - t0) / 100);
            }
            dial = ((dial % 100) - (delta % 100) + 100) % 100;
        } else if (direction == 'R') {
            crossed_zero += (dial + delta) / 100;
            dial = ((dial % 100) + (delta % 100)) % 100;
        } else {
            BAILF("Bad direction %c", direction);
        }
        if (dial < 0 || dial > 99) {
            BAILF("after %s, dial is %d", line.c_str(), dial);
        }
        if (dial == 0) {
            landed_on_zero++;
        }
        DEBUGF("%s -> %d; landed %d; crossed %d\n", line.c_str(), dial, landed_on_zero, crossed_zero);
        processed++;
    }

public:
    void solve_part1() override {
        read_input_lines([this] (std::string line) {
            apply_rotation(line);
        });
        std::printf("Password: %d\n", landed_on_zero);
        std::printf("Processed %d lines\n", processed);
    }

    void solve_part2() override {
        read_input_lines([this] (std::string line) {
            apply_rotation(line);
        });
        std::printf("Password: %d\n", crossed_zero);
        std::printf("Processed %d lines\n", processed);
    }
};

RunAOC(Day1)
