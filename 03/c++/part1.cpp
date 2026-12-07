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

int main() {
  const auto data = readFileToVector();
  const std::uint32_t size = data[0].size();

  std::uint32_t squares = 0;

  for (std::uint32_t x = 0; x < size; ++x) {
    for (std::uint32_t y = 0; y < size; ++y) {
      if (data[y][x] == '#') {
        for (std::uint32_t length = 1; ((x + length < size) && (y + length < size)); ++length) {
          if ((data[y][x + length] == '#') &&
              (data[y + length][x] == '#') &&
              (data[y + length][x + length] == '#')) {
            ++squares;
          }
        }
      }
    }
  }

  std::cout << "Number of squares = " << squares << '\n';
}
