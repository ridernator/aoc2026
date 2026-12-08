#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <ranges>
#include <set>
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

  std::uint32_t corner1 = 0;
  std::uint32_t corner1Link1 = 0;
  std::uint32_t corner1Link2 = 0;
  std::uint32_t corner2 = 0;
  std::uint32_t corner2Link1 = 0;
  std::uint32_t corner2Link2 = 0;

  for (const auto& [light, links] : connections) {
    if (links.size() == 2) {
      if (corner1 == 0) {
        corner1 = light;
        corner1Link1 = links[0];
        corner1Link2 = links[1];
      } else if (corner2 == 0) {
        corner2 = light;
        corner2Link1 = links[0];
        corner2Link2 = links[1];
      } else {
        break;
      }
    }
  }

  while (corner1 != corner2) {
    auto newCorner1 = std::find_if(connections.begin(), connections.end(), [&corner1, &corner1Link1, &corner1Link2] (const auto& connection) {
      return ((connection.first != corner1) &&
              (std::find(connection.second.begin(), connection.second.end(), corner1Link1) != connection.second.end()) &&
              (std::find(connection.second.begin(), connection.second.end(), corner1Link2) != connection.second.end()));
    });

    auto newCorner2 = std::find_if(connections.begin(), connections.end(), [&corner2, &corner2Link1, &corner2Link2] (const auto& connection) {
      return ((connection.first != corner2) &&
              (std::find(connection.second.begin(), connection.second.end(), corner2Link1) != connection.second.end()) &&
              (std::find(connection.second.begin(), connection.second.end(), corner2Link2) != connection.second.end()));
    });

    corner1 = newCorner1->first;
    corner2 = newCorner2->first;

    std::vector<std::uint32_t> newCorner1Links;

    std::copy_if(newCorner1->second.begin(), newCorner1->second.end(), std::back_inserter(newCorner1Links), [&corner1Link1, &corner1Link2] (const std::uint32_t link) {
      return ((link != corner1Link1) && (link != corner1Link2));
    });

    corner1Link1 = newCorner1Links[0];
    corner1Link2 = newCorner1Links[1];

    std::vector<std::uint32_t> newCorner2Links;

    std::copy_if(newCorner2->second.begin(), newCorner2->second.end(), std::back_inserter(newCorner2Links), [&corner2Link1, &corner2Link2] (const std::uint32_t link) {
      return ((link != corner2Link1) && (link != corner2Link2));
    });

    corner2Link1 = newCorner2Links[0];
    corner2Link2 = newCorner2Links[1];
  }

  std::cout << "Middle light is " << corner1 << '\n';
}
