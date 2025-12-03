#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>

#include <boost/program_options.hpp>

namespace po = boost::program_options;

class AOC {
public:
  AOC(const char *input_path_, bool debug);
  virtual void solve_part1() = 0;
  virtual void solve_part2() = 0;

protected:
  const char *input_path;
  bool debug;

  void read_input_lines(std::function<void(std::string line)> fn) {
    read_input_chunks('\n', fn);
  }

  void read_input_chunks(char sep, std::function<void(std::string chunk)> fn) {
    std::ifstream strm(input_path);
    if (!strm.good()) {
      fprintf(stderr, "ERROR: %s does not exist\n", input_path);
      exit(1);
    }
    for (std::string line; std::getline(strm, line, sep);) {
      fn(line);
    }
  }
};

AOC::AOC(const char *input_path_, bool debug_) {
  input_path = input_path_;
  debug = debug_;
}

template <typename Clazz> int _aoc_main(int argc, char *argv[]) {
  static_assert(std::is_base_of<AOC, Clazz>::value, "not subclass of AOC");

  po::options_description desc(typeid(Clazz).name());
  int part;
  std::string file;

  // clang-format off
  desc.add_options()
    ("help", "produce help message")
    ("file", po::value<std::string>(&file)->default_value("input.txt"),"input file")
    ("debug", "Debug")
    ("part", po::value<int>(&part)->default_value(1), "part to run")
  ;
  // clang-format on

  po::variables_map vm;
  po::store(po::command_line_parser(argc, argv).options(desc).run(), vm);
  po::notify(vm);

  if (vm.count("help")) {
    std::cout << desc << std::endl;
    return 1;
  }

  Clazz aoc(file.c_str(), vm.count("debug") > 0);
  switch (part) {
  case 1:
    aoc.solve_part1();
    return 0;
  case 2:
    aoc.solve_part2();
    return 0;
  default:
    fprintf(stderr, "Invalid day");
    return 1;
  }
}

#define RunAOC(Clazz)                                                          \
  int main(int argc, char *argv[]) { return _aoc_main<Clazz>(argc, argv); }

#define DEBUGF(msg, ...)                                                       \
  {                                                                            \
    if (debug) {                                                               \
      printf(msg, __VA_ARGS__);                                                \
    }                                                                          \
  }
#define BAILF(msg, ...)                                                        \
  {                                                                            \
    fprintf(stderr, "BAIL " __FILE__ ":%d: " msg, __LINE__, __VA_ARGS__);      \
    exit(1);                                                                   \
  }
