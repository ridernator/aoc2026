#include <cstddef>
#include <cstdint>
#include <iostream>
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
  const auto barcodes = readFileToVector();

  std::uint32_t instructions = 0;

  for (const auto& barcode : barcodes) {
    std::uint32_t length = 1;
    bool match = false;

    while (!match) {
      match = true;

      std::string possible(length, '?');

      for (std::size_t index = 0; index < barcode.size(); ++index) {
        if (barcode[index] != possible[index % length]) {
          if (possible[index % length] == '?') {
            possible[index % length] = barcode[index];
          } else if (barcode[index] != '?') {
            match = false;

            ++length;

            break;
          }
        }
      }
    }

    instructions += length;
  }

  std::cout << "Fewest instructions = " << instructions << '\n';
}
