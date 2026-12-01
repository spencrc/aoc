#include <cstdlib>
#include <fstream>
#include <print>
#include <queue>
#include <unordered_map>
#include <vector>

constexpr std::size_t k = 3;

void printdie(std::format_string<> fmt) {
  std::println(stderr, fmt);
  std::exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc != 2)
    printdie("incorrect number of arguments! should pass input file");

  char *filename = argv[1];

  std::ifstream file(filename);
  if (!file.is_open())
    printdie("failed to open input file!");

  std::string line;
  std::unordered_map<int, std::size_t> counts;
  while (std::getline(file, line)) {
    int id = std::stoi(line);
    counts[id]++;
  }

  using id_freq = std::pair<int, std::size_t>;
  std::priority_queue<id_freq, std::vector<id_freq>, std::greater<>>
      most_common;
  std::priority_queue<id_freq> least_common;
  for (const auto &[id, freq] : counts) {
    most_common.push({freq, id});
    least_common.push({freq, id});
    if (most_common.size() > k)
      most_common.pop();
    if (least_common.size() > k)
      least_common.pop();
  }

  int first_result = 1;
  while (!most_common.empty()) {
    first_result *= most_common.top().second;
    most_common.pop();
  }
  std::println("The result, based on the {} MOST common, is: {}", k,
               first_result);

  int second_result = 1;
  while (!least_common.empty()) {
    second_result *= least_common.top().second;
    least_common.pop();
  }

  std::println("The result, based on the {} LEAST common, is: {}", k,
               second_result);

  return EXIT_SUCCESS;
}