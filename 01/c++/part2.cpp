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

struct Pair {
  std::uint32_t num;
  std::uint32_t count;
};

int main() {
  const auto lines = readFileToVector();

  std::map<std::uint32_t, std::uint32_t> nums;

  for (const auto& line : lines) {
    nums[std::stoul(line)]++;
  }

  std::vector<Pair> output;

  for (const auto& [num, size] : nums) {
    output.push_back({num, size});
  }

  std::sort(output.begin(), output.end(), [] (Pair a, Pair b) {
    return a.count < b.count;
  });

  std::uint32_t result = output[0].num * output[1].num * output[2].num;

  std::cout << "Three IDs multiplied together = " << result << '\n';
}
