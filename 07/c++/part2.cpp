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
 */
auto readFile(const std::string& filename = INPUT) -> std::stringstream {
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
 */
auto readFileToVector(const std::string& filename = INPUT) -> std::vector<std::string> {
  std::ifstream fileStream(filename);
  std::string string;
  std::vector<std::string> returnVal;

  while (std::getline(fileStream, string)) {
    returnVal.push_back(string);
  }

  return returnVal;
}

struct Position {
  std::uint32_t x;
  std::uint32_t y;
};

auto main() -> int {
  auto lines = readFileToVector();
  std::map<std::string, Position> positions;
  std::string tempString;

  bool tokenFound = true;
  while (tokenFound) {
    tokenFound = false;

    for (std::size_t index = 0; index < lines.size(); ++index) {
      if (lines[index].find("at") != std::string::npos) {
        std::string token = lines[index].substr(0, lines[index].find(' '));
        std::uint32_t x = std::stoul(lines[index].substr(lines[index].find_last_of(' ') + 1, lines[index].find(',') - (lines[index].find_last_of(' ') + 1)));
        std::uint32_t y = std::stoul(lines[index].substr(lines[index].find(',') + 1));

        positions[token] = {x, y};

        lines.erase(lines.begin() + index);

        tokenFound = true;

        break;
      }
    }
  }

  std::size_t oldPositionsSize = 0;

  while (positions.size() != oldPositionsSize) {
    oldPositionsSize = positions.size();

    for (std::size_t index = 0; index < lines.size(); ++index) {
      if (lines[index].find("from") != std::string::npos) {
        std::string token = lines[index].substr(0, lines[index].find(' '));
        std::string fromToken = lines[index].substr(lines[index].find_last_of(' ') + 1);
        std::int32_t xOffset = std::stoi(lines[index].substr(lines[index].find("is") + 3, lines[index].find(',') - (lines[index].find("is") + 3)));
        std::int32_t yOffset = std::stoi(lines[index].substr(lines[index].find(',') + 1));

        if (positions.count(fromToken) != 0) {
          positions[token] = {positions[fromToken].x + xOffset, positions[fromToken].y + yOffset};

          lines.erase(lines.begin() + index);

          break;
        } else if (positions.count(token) != 0) {  // Reverse from
          positions[fromToken] = {positions[token].x - xOffset, positions[token].y - yOffset};

          lines.erase(lines.begin() + index);

          break;
        }
      } else if (lines[index].find("between") != std::string::npos) {
        std::string token = lines[index].substr(0, lines[index].find(' '));
        std::string betweenTokenA = lines[index].substr(lines[index].find("between") + 8, lines[index].find("and") - (lines[index].find("between") + 9));
        std::string betweenTokenB = lines[index].substr(lines[index].find_last_of(' ') + 1);

        if ((positions.count(betweenTokenA) != 0) &&
            (positions.count(betweenTokenB) != 0)) {
          positions[token] = {(positions[betweenTokenA].x + positions[betweenTokenB].x) / 2,
                              (positions[betweenTokenA].y + positions[betweenTokenB].y) / 2};

          lines.erase(lines.begin() + index);

          break;
        } else if ((positions.count(token) != 0) &&
                   (positions.count(betweenTokenA) != 0)) {
          positions[betweenTokenB] = {positions[betweenTokenA].x + (2 * (positions[token].x - positions[betweenTokenA].x)),
                                      positions[betweenTokenA].y + (2 * (positions[token].y - positions[betweenTokenA].y))};

          lines.erase(lines.begin() + index);

          break;
        } else if ((positions.count(token) != 0) &&
                   (positions.count(betweenTokenB) != 0)) {
          positions[betweenTokenA] = {positions[betweenTokenB].x + (2 * (positions[token].x - positions[betweenTokenB].x)),
                                      positions[betweenTokenB].y + (2 * (positions[token].y - positions[betweenTokenB].y))};

          lines.erase(lines.begin() + index);

          break;
        }
      }
    }
  }

  for (const auto& line : lines) {
    std::cout << line << '\n';
  }

  std::cout << "X is at (" << positions["X"].x << ',' << positions["X"].y << ")\n";
}
