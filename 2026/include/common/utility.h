#ifndef UTILITY_H
#define UTILITY_H

#include <format>
#include <fstream>
#include <print>

template <typename... Args>
[[noreturn]] void printdie(std::format_string<Args...> fmt, Args &&...args) {
  std::println(stderr, fmt, std::forward<Args>(args)...);
  std::exit(EXIT_FAILURE);
}

std::ifstream get_input_fstream(int argc, char *const argv[]);

#endif // UTILITY_H