#include "common/printordie.h"
#include <cstdlib>
#include <fstream>
#include <unordered_map>
#include <vector>

int main(int argc, char *argv[]) {
  if (argc != 2)
    printdie("incorrect number of arguments! should pass input file");

  char *filename = argv[1];

  std::ifstream file(filename);
  if (!file.is_open())
    printdie("failed to open input file!");

  std::vector<std::string> lines{};
  std::string input;
  while (std::getline(file, input))
    lines.push_back(input);

  const std::size_t R{lines.size()}, C{lines[0].size()};

  using uvec2 = std::pair<std::size_t, std::size_t>;
  using uvec2_vector = std::vector<uvec2>;
  std::unordered_map<std::size_t, uvec2_vector> diagonals;

  std::size_t count = 0;
  for (std::size_t i = 0; i < R; i++) {
    for (std::size_t j = 0; j < C; j++) {
      if (lines[i][j] == '.')
        continue;
      std::size_t diag = (C - 1) + i - j;
      diagonals.emplace(diag, uvec2_vector{});
      for (const uvec2 &v : diagonals[diag]) {
        if (lines[v.first][j] == '#' and lines[i][v.second] == '#') {
          count += 1;
        }
      }
      diagonals[diag].push_back({i, j});
    }
  }

  std::println("The result is {}!", count);

  return EXIT_SUCCESS;
}