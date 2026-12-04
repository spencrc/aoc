#ifndef PRINTORDIE_H
#define PRINTORDIE_H

#include <cstdlib>
#include <format>
#include <print>
#include <utility>

template <typename... Args>
[[noreturn]] void printdie(std::format_string<Args...> fmt, Args &&...args) {
  std::println(stderr, fmt, std::forward<Args>(args)...);
  std::exit(EXIT_FAILURE);
}

#endif // PRINTORDIE_H