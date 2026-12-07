#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>

#define INPUT "../data/input"

/**
 * Read a file entirely into a stringstream
 *
 * @param The name of the file to read
 * @return The contents of the file
 **/
std::stringstream readFile(const std::string& filename = INPUT) {
  std::ifstream fileStream(filename);
  std::stringstream returnVal;

  returnVal << fileStream.rdbuf();

  return returnVal;
}

/**
 * Read a file entirely into a vector of strings
 *
 * @param The name of the file to read
 * @return The vector of lines in the file
 **/
std::vector<std::string> readFileToVector(const std::string& filename = INPUT) {
  std::ifstream fileStream(filename);
  std::string string;
  std::vector<std::string> returnVal;

  while (std::getline(fileStream, string)) {
    returnVal.push_back(string);
  }

  return returnVal;
}

std::map<char, std::uint32_t> lookup = {{'r', 0}, {'o', 1},
                                        {'y', 2}, {'g', 3},
                                        {'b', 4}, {'v', 5}};

std::string reverseLookup = "rvbgyo";

std::string convertProgram(const std::string& program) {
  std::string returnVal;

  for (const auto& letter : reverseLookup) {
    std::uint32_t count = std::count(program.begin(), program.end(), letter);

    for (std::uint32_t index = 0; index < count; ++index) {
      returnVal += letter;
    }
  }

  return returnVal;
}

int main() {
  const auto program = convertProgram(readFileToVector()[0]);

  std::uint32_t index = 0;
  std::uint32_t target;

  for (const auto& letter : program) {
    target = lookup[letter];
    ++index;

    while (index % 6 != target) {
      ++index;
    }
  }

  std::cout << "Distance travelled was " << index << '\n';
}
