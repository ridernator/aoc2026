#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <sstream>
#include <fstream>
#include <utility>
#include <vector>

#define INPUT "../data/input"

/**
 * Read a file entirely into a stringstream
 *
 * @param The name of the file to read
 * @return The contents of the file
 **/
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
 **/
auto readFileToVector(const std::string& filename = INPUT) -> std::vector<std::string> {
  std::ifstream fileStream(filename);
  std::string string;
  std::vector<std::string> returnVal;

  while (std::getline(fileStream, string)) {
    returnVal.push_back(string);
  }

  return returnVal;
}

auto findLightPos(const std::uint32_t                            id,
                  const std::vector<std::vector<std::uint32_t>>& grid) -> std::pair<std::int32_t, std::int32_t> {
  std::pair<std::int32_t, std::int32_t> pos = {0, 0};

  for (std::uint32_t y = 0; y < grid.size(); ++y) {
    for (std::uint32_t x = 0; x < grid[0].size(); ++x) {
      if (grid[y][x] == id) {
        pos.first = x;
        pos.second = y;

        break;
      }
    }
  }

  return pos;
}

auto rotate(const std::vector<std::vector<std::uint32_t>>& grid) -> std::vector<std::vector<std::uint32_t>> {
  std::vector<std::vector<std::uint32_t>> result;

  for (std::uint32_t index = 0; index < grid.size(); ++index) {
    result.push_back({});
  }

  for (std::uint32_t index1 = 0; index1 < grid.size(); ++index1) {
    for (std::int32_t index2 = grid.size() - 1; index2 >= 0; --index2) {
      result[(grid.size() - 1) - index2].push_back(grid[index1][index2]);
    }
  }

  return result;
}

auto flip(const std::vector<std::vector<std::uint32_t>>& grid) -> std::vector<std::vector<std::uint32_t>> {
  std::vector<std::vector<std::uint32_t>> result;

  for (std::uint32_t index = 0; index < grid.size(); ++index) {
    result.push_back(grid[index]);
    std::reverse(result[index].begin(), result[index].end());
  }

  return result;
}

auto main() -> int {
  const auto rules = readFileToVector();
  std::map<std::uint32_t, std::vector<std::uint32_t>> connections;

  for (const auto& rule : rules) {
    std::uint32_t leftNum = std::stoul(rule.substr(0, rule.find_first_of("-")));

    std::stringstream ss(rule.substr(rule.find_first_of("-") + 1));
    std::string token;

    std::set<std::uint32_t> rightNums;
    while (std::getline(ss, token, ',')) {
      rightNums.insert(std::stoul(token));
    }

    for (const auto& rightNum : rightNums) {
      connections[leftNum].push_back(rightNum);
      connections[rightNum].push_back(leftNum);
    }
  }

  const std::uint32_t size = std::sqrt(connections.size());

  std::vector<std::vector<std::uint32_t>> grid;

  // Top row
  std::vector<std::uint32_t> topRow;
  const auto& corner = std::find_if(connections.begin(), connections.end(), [] (const auto& connection) {
    return (connection.second.size() == 2);
  });

  topRow.push_back(corner->first);
  connections.erase(corner->first);

  for (std::uint32_t xIndex = 1; xIndex < size; ++xIndex) {
    const auto& light = std::find_if(connections.begin(), connections.end(), [&xIndex, &topRow] (const auto& connection) {
      return ((connection.second.size() <= 3) &&
              (std::count(connection.second.begin(), connection.second.end(), topRow[xIndex - 1]) == 1));
    });

    topRow.push_back(light->first);
    connections.erase(light->first);
  }

  grid.push_back(topRow);

  // Other rows
  for (std::uint32_t yIndex = 1; yIndex < size; ++yIndex) {
    std::vector<std::uint32_t> row;
    const auto& edge = std::find_if(connections.begin(), connections.end(), [&yIndex, &grid] (const auto& connection) {
      return (std::count(connection.second.begin(), connection.second.end(), grid[yIndex - 1][0]) == 1);
    });

    row.push_back(edge->first);
    connections.erase(edge->first);

    for (std::uint32_t xIndex = 1; xIndex < size; ++xIndex) {
      const auto& light = std::find_if(connections.begin(), connections.end(), [&xIndex, &yIndex, &row, &grid] (const auto& connection) {
        return ((std::count(connection.second.begin(), connection.second.end(), row[xIndex - 1]) == 1) &&
                (std::count(connection.second.begin(), connection.second.end(), grid[yIndex - 1][xIndex]) == 1));
      });

      row.push_back(light->first);
      connections.erase(light->first);
    }

    grid.push_back(row);
  }

  std::pair<std::int32_t, std::int32_t> light1Pos = {47, 30};
  std::pair<std::int32_t, std::int32_t> light2Pos = {29, 59};
  std::pair<std::int32_t, std::int32_t> light3Pos = {56, 35};

  std::pair<std::int32_t, std::int32_t> light1PosActual;
  std::pair<std::int32_t, std::int32_t> light2PosActual;
  std::pair<std::int32_t, std::int32_t> light3PosActual;

  std::int32_t xOffset;
  std::int32_t yOffset;

  for (std::uint8_t flipIndex = 0; flipIndex < 2; ++flipIndex) {
    for (std::uint8_t rotateIndex = 0; rotateIndex < 4; ++rotateIndex) {
      light1PosActual = findLightPos(1, grid);
      light2PosActual = findLightPos(2, grid);
      light3PosActual = findLightPos(3, grid);

      xOffset = light1Pos.first - light1PosActual.first;
      yOffset = light1Pos.second - light1PosActual.second;

      if ((light2Pos.first - light2PosActual.first == xOffset) &&
          (light3Pos.first - light3PosActual.first == xOffset) &&
          (light2Pos.second - light2PosActual.second == yOffset) &&
          (light3Pos.second - light3PosActual.second == yOffset)) {
        std::pair<std::int32_t, std::int32_t> coordsActual = findLightPos(2026, grid);
        std::cout << "Coordinates are " << (coordsActual.first + xOffset) << "," << (coordsActual.second + yOffset) << '\n';

        std::exit(0);
      }

      grid = rotate(grid);
    }

    grid = flip(grid);
  }
}
