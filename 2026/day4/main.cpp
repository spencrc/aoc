#include "common/printordie.h"
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <string_view>
#include <unordered_set>
#include <vector>

using char_set = std::unordered_set<char>;

bool all_chars_same(std::string_view s) {
  char prev = s[0];
  for (std::size_t i = 1; i < s.size(); i++) {
    if (prev != s[i])
      return false;
    prev = s[i];
  }
  return true;
}

std::string repeat_str(std::string_view s, std::size_t n) {
  if (s.empty() or n <= 0)
    return "";

  std::string result;
  result.reserve(s.size() * n);

  for (std::size_t i = 0; i < n; i++) {
    result += s;
  }

  return result;
}

bool compare_str(std::string_view a, std::string_view b) {
  std::size_t n = std::min(a.size(), b.size());
  for (std::size_t i = 0; i < n; i++) {
    if (a[i] == '?' or b[i] == '?')
      continue;
    if (a[i] != b[i])
      return false;
  }
  return true;
}

std::size_t backtrack(std::size_t i, std::string path, std::string_view target,
                      char_set &set, std::size_t &best) {
  if (i >= best)
    return i;

  if (!path.empty()) {
    double repeat_multiplier =
        std::ceil(target.size() / static_cast<double>(path.size()));
    std::string repeated_path =
        repeat_str(path, static_cast<std::size_t>(repeat_multiplier));
    if (compare_str(target, repeated_path)) {
      best = std::min(best, path.size());
      return path.size();
    }
  }

  std::vector<std::size_t> results;
  for (const char c : set) {
    results.push_back(backtrack(i + 1, path + c, target, set, best));
  }

  // shouldnt be empty
  return *std::min_element(results.begin(), results.end());
}

char_set get_char_set(std::string_view s) {
  char_set chars_seen{};
  for (const char c : s) {
    if (c == '?')
      continue;
    chars_seen.emplace(c);
  }
  return chars_seen;
}

int main(int argc, char *argv[]) {
  if (argc != 2)
    printdie("incorrect number of arguments! should pass input file");

  char *filename = argv[1];

  std::ifstream file(filename);
  if (!file.is_open())
    printdie("failed to open input file!");

  std::size_t total = 0;
  std::string line;
  std::string flattened;
  while (std::getline(file, line)) {
    if (all_chars_same(line)) {
      total += 1;
      continue;
    }
    char_set set = get_char_set(line);
    std::size_t best = line.size();
    total += backtrack(0, "", line, set, best);
  }

  std::println("Total number of inputs required is {}!", total);

  return EXIT_SUCCESS;
}