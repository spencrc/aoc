#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <print>
#include <unordered_map>

template <typename... Args>
[[noreturn]] void printdie(std::format_string<Args...> fmt, Args &&...args) {
  std::println(stderr, fmt, std::forward<Args>(args)...);
  std::exit(EXIT_FAILURE);
}

const std::unordered_map<char, uint32_t> roygbv_to_int{
    {'r', 6}, {'o', 5}, {'y', 4}, {'g', 3}, {'b', 2}, {'v', 1},
};

constexpr std::array<char, 6> int_to_roygbv{
    'r', 'o', 'y', 'g', 'b', 'v',
};

uint32_t distanceFromChar(uint32_t currentDistance, char input) {
  if (!roygbv_to_int.contains(input))
    printdie("invalid input character{}!", input);
  char cur_letter = int_to_roygbv[currentDistance % 6];
  int32_t diff = roygbv_to_int.at(cur_letter) - roygbv_to_int.at(input);
  if (diff <= 0)
    return 6 + static_cast<uint32_t>(diff);
  return static_cast<uint32_t>(diff);
}

int main(int argc, char *argv[]) {
  if (argc != 2)
    printdie("incorrect number of arguments! should pass input file");

  char *filename = argv[1];

  std::ifstream file(filename);
  if (!file.is_open())
    printdie("failed to open input file!");

  std::string input;
  std::getline(file, input);
  std::uint32_t result = 0;
  for (const char &ch : input) {
    result += distanceFromChar(result, ch);
  }

  std::println("The result is {}!", result);
  std::println("The result with the best possible ordering is {}!",
               input.size() * 6 - 5);

  return EXIT_SUCCESS;
}