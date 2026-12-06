#include "common/utility.h"

std::ifstream get_input_fstream(int argc, char *const argv[]) {
  if (argc != 2)
    throw std::runtime_error(
        "incorrect number of arguments! should pass input file");

  char *filename = argv[1];

  std::ifstream file(filename);
  if (!file.is_open())
    throw std::runtime_error("failed to open input file!");

  return file;
}