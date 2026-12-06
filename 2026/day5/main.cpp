#include "common/utility.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <variant>

template <class... Ts> struct overloads : Ts... {
  using Ts::operator()...;
};

namespace day5 {
struct num {
  std::uint32_t val;
};
struct mult {};
struct div {};
struct arrow {};
struct oct {};
struct bksp {};

using token = std::variant<num, mult, div, arrow, oct, bksp>;

token get_num_token(std::string_view &input) {
  std::string num_str{};
  char cur_char = input[0];
  std::size_t traversed = 0;
  while (traversed < input.size() and std::isdigit(cur_char)) {
    cur_char = input[traversed];
    num_str += cur_char;
    traversed++;
  }
  input.remove_prefix(traversed - 1);
  return num{static_cast<std::uint32_t>(std::stoi(num_str))};
}

token get_ident_token(std::string_view &input) {
  if (input.size() < 3) {
    throw std::runtime_error("input must be >= 3!");
  } else if (input.substr(0, 3) == "oct") {
    input.remove_prefix(3);
    return oct{};
  }

  if (input.size() < 4) {
    throw std::runtime_error("input must be >= 3!");
  } else if (input.substr(0, 4) == "bksp") {
    input.remove_prefix(4);
    return bksp{};
  }

  throw std::runtime_error(
      std::format("{} is an invalid identifier!", input.substr(0, 4)));
}

token get_token(std::string_view &input) {
  char cur_char = input[0];
  if (std::isdigit(cur_char)) {
    return get_num_token(input);
  } else if (std::isalpha(cur_char)) {
    return get_ident_token(input);
  } else if (cur_char == '*') {
    input.remove_prefix(1);
    return mult{};
  } else if (cur_char == '/') {
    input.remove_prefix(1);
    return div{};
  }

  if (input.size() < 2)
    throw std::runtime_error(std::format("{} is an invalid token!", input));

  char next_char = input[1];
  if (cur_char == '-' and next_char == '>') {
    input.remove_prefix(2);
    return arrow{};
  }

  throw std::runtime_error(
      std::format("{} is an invalid token!", input.substr(0, 2)));
}

} // namespace day5

inline std::string parse_num(day5::num n, std::string_view num_str) {
  std::string result(num_str);
  result += n.val;
  return result;
}

std::string parse_unary_op(day5::token op, std::string_view num_str,
                           std::string_view &input) {
  day5::token tok = day5::get_token(input);
  const auto *n = std::get_if<day5::num>(&tok);
  if (!n)
    throw std::runtime_error(
        std::format("{} is NOT a num token!", typeid(tok).name()));

  uint32_t val;
  std::from_chars(num_str.data(), num_str.data() + num_str.size(), val);
  if (std::get_if<day5::mult>(&op)) {
    return std::format("{}", val * n->val);
  } else if (std::get_if<day5::div>(&op)) {
    return std::format("{}", std::floor(val / n->val));
  }

  throw std::runtime_error(
      std::format("{} is an unexpected token type!", typeid(op).name()));
}

std::string parse_arrow(day5::num num_a, day5::num num_b,
                        std::string_view num_str) {
  char a = static_cast<char>(num_a.val + '0');
  char b = static_cast<char>(num_b.val + '0');
  std::string result{};
  for (const char ch : num_str) {
    if (ch == a)
      result += b;
  }
  return result;
}

int main(int argc, char *argv[]) {
  // std::ifstream file = get_input_fstream(argc, argv);

  std::string_view input = "5555-";
  std::string output;

  //   const auto visitor =
  //       overloads{[](day5::num n) { return n.val; },
  //                 [](std::string_view s) { std::println("string = “{}”", s);
  //                 },
  //                 [](const Base &) { std::println("base"); }};

  while (!input.empty()) {
    day5::token tok = day5::get_token(input);
  }

  return EXIT_SUCCESS;
}